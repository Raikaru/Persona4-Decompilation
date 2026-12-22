import contextlib
import io
from pathlib import Path
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from audit_source_plausibility import findings, gate_self_cast_macros, main, self_cast_macros
from decomp_lint import Source


class PlausibilityAuditTests(unittest.TestCase):
    def test_reports_only_literal_byte_offsets_in_marked_first_party_c(self):
        fixtures = """// FUN_00194FF0
void live(void *record) {
    const char *s = "*(u32 *)((u8 *)record + 8)";
    // *(u32 *)((u8 *)record + 8);
    *(u32 *)((u8 *)record + 0) = 1;
    *(u32 *)((u8 *)record + offset) = 1;
    *(u32 *)((u8 *)record + 0x18) = 1;
    *((u16 *) (record + 0x20)) = 1;
}
void unmarked(void *record) { *(u32 *)((u8 *)record + 8) = 1; }
// FUN_00195010 NONMATCHING
void near(void *record) { *(u32 *)((u8 *)record + 8) = 1; }
"""
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "unit.c"
            path.write_text(fixtures, encoding="utf-8")
            self.assertEqual(list(findings(path, "src/unit.c")),
                             [(7, 0x00194FF0, "live", "*(u32 *)((u8 *)record + 0x18)"),
                              (8, 0x00194FF0, "live", "*((u16 *) (record + 0x20))")])
            self.assertEqual(list(findings(path, "src/cri/unit.c")), [])


class CallbackCastAuditTests(unittest.TestCase):
    source = """// FUN_001D6170
u8 callback(u32 *work) {
    return 0;
}
// FUN_001D6240
void install(void) {
    register_callback((s32 (*)(u8 *))callback);
    register_callback((u8 (*)(void *))callback);
    register_callback((unsigned char (*)(unsigned int *))callback);
    register_callback((s32 (*)())callback);
    register_callback((Unknown (*)(u8 *))callback);
    register_callback((s32 (*)(u8 *))unresolved);
    // register_callback((s32 (*)(u8 *))callback);
    const char *s = "register_callback((s32 (*)(u8 *))callback)";
}
"""

    def hits(self, code, relative="src/unit.c"):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "unit.c"
            path.write_text(code, encoding="utf-8")
            return list(findings(path, relative, callback_casts=True))

    def test_known_scalar_return_diff_only(self):
        self.assertEqual(self.hits(self.source), [
            (7, 0x001D6240, "install",
             "callback (0x001D6170): u8(ptr) -> s32(ptr)")])

    def test_abstains_on_ambiguous_owners_nonmatching_and_vendor(self):
        self.assertEqual(self.hits(self.source.replace("FUN_001D6170",
                                                       "FUN_001D6170 NONMATCHING")), [])
        self.assertEqual(self.hits(self.source.replace("FUN_001D6240",
                                                       "FUN_001D6240 NONMATCHING")), [])
        self.assertEqual(self.hits(self.source + """
// FUN_001D6270
u8 callback(u32 *work) {
    return 1;
}
"""), [])
        self.assertEqual(self.hits(self.source, "src/cri/unit.c"), [])
        self.assertEqual(self.hits(self.source.replace("    register_callback(",
                                                       "#if TEST\n    register_callback(", 1)), [])

    def test_packet_condition_and_same_class_render_callback(self):
        # Reduced, frozen P4 witnesses: don't pin the audit to source debt
        # that a future cleanup is meant to remove.
        packet = """// FUN_001D6170
u8 btlFormationHasEntry(u32 *work) {
    return work[6] != 0;
}
// FUN_001D6240
BtlPacket *btlFormationCreatePacket(u32 formation) {
    BtlPacket *packet = btlPacketAlloc(0x301, 0x20);
    packet->conditionFunc = (s32 (*)(u8 *))btlFormationHasEntry;
    return packet;
}
"""
        self.assertEqual(self.hits(packet), [
            (8, 0x001D6240, "btlFormationCreatePacket",
             "btlFormationHasEntry (0x001D6170): u8(ptr) -> s32(ptr)")])
        render = """// FUN_00188030
void FldLmapSkyState7100D(void) {
    RpSkyRenderStateSet(3, 0x7100D);
}
// FUN_00188590
void FldLmapDrawSlotMarker(u8 *work) {
    queueNode->callback = (void (*)(void))FldLmapSkyState7100D;
}
"""
        self.assertEqual(self.hits(render), [])
        # Named callback typedefs and an indirect dispatch are intentionally
        # outside the narrow explicit-signature review.
        self.assertEqual(self.hits(packet.replace(
            "(s32 (*)(u8 *))", "(BtlPacketConditionFunc)")), [])
        self.assertEqual(self.hits(packet.replace(
            "btlFormationHasEntry;", "otherNode->conditionFunc;")), [])

    def test_opt_in_review_not_default_gate(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            path = root / "src/unit.c"
            path.parent.mkdir()
            path.write_text(self.source, encoding="utf-8")
            with mock.patch("audit_source_plausibility.verify.REPO", root):
                with contextlib.redirect_stdout(io.StringIO()) as out:
                    self.assertEqual(main([str(path)]), 0)
                self.assertNotIn("callback-cast", out.getvalue())
                with contextlib.redirect_stdout(io.StringIO()) as out:
                    self.assertEqual(main(["--callback-casts", str(path)]), 0)
                self.assertIn("1 callback-cast review sites", out.getvalue())


class LayoutCastAuditTests(unittest.TestCase):
    # Selected declarations/statements from both atomic callbacks before
    # d6f18bd9. Keep the independent layout declaration in the fixture.
    legacy_payload = """typedef struct RpIntersection RpIntersection;
struct RpIntersection
{
    union
    {
        u_long128 sphereBits;
        struct { RwV3d start; RwV3d end; } line;
        RwV3d point;
        struct { RwV3d center; f32 radius; } sphere;
    } t;
    s32 type;
};
"""
    legacy_atomic = """// FUN_0016B350
RpCollisionTriangle *FldFrame_RaycastTriangle(RpIntersection *intersection,
    RpCollisionTriangle *triangle, f32 fraction, void *data)
{
    const RwV3d *line = (const RwV3d *)intersection;
    FldFrameRaycast *raycast = data;
    typedef struct FldFrameLine
    {
        RwV3d point[2];
    } FldFrameLine;
    FldFrameLine lineCopy;
    RwV3d segment;

    lineCopy = *(const FldFrameLine*)line;
    if (raycast->nearestFraction > fraction)
    {
        segment.x = lineCopy.point[1].x - lineCopy.point[0].x;
    }
    return triangle;
}
"""

    def hits(self, text, relative="src/unit.c"):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "unit.c"
            path.write_text(text, encoding="utf-8")
            return list(findings(path, relative, layout_casts=True))

    def test_old_atomic_callbacks_report_the_equivalent_member(self):
        local = self.legacy_atomic.replace("0016B350", "0016B770").replace(
            "FldFrame_RaycastTriangle", "FldFrame_RaycastTriangleLocal")
        source = self.legacy_payload + self.legacy_atomic + local
        hits = self.hits(source)
        casts = [i for i, line in enumerate(source.splitlines(), 1)
                 if "= (const RwV3d *)intersection;" in line]
        self.assertEqual([(line, addr, name) for line, addr, name, _ in hits], [
            (casts[0], 0x0016B350, "FldFrame_RaycastTriangle"),
            (casts[1], 0x0016B770, "FldFrame_RaycastTriangleLocal"),
        ])
        for _, _, _, description in hits:
            self.assertIn("&intersection->t.line", description)
        self.assertEqual(self.hits(source, relative="src/cri/unit.c"), [])
        self.assertEqual(self.hits(source.replace(
            "// FUN_0016B350", "// FUN_0016B350 NONMATCHING").replace(
            "// FUN_0016B770", "// FUN_0016B770 NONMATCHING")), [])

    def test_cast_without_proven_payload_and_snapshot_is_not_reported(self):
        source = self.legacy_payload + self.legacy_atomic
        for text in (
            self.legacy_atomic,
            source.replace("RwV3d end;", "f32 end;"),
            source.replace("line;\n        RwV3d point;", "edge;\n        RwV3d point;"),
            source.replace("RpIntersection *intersection,", "void *intersection,"),
            source.replace("RwV3d point[2];", "RwV3d point[3];"),
            source.replace("lineCopy = *(const FldFrameLine*)line;", "segment = *line;"),
            source.replace("    lineCopy = ", "    line = replacement;\n    lineCopy = "),
            source.replace("    typedef struct FldFrameLine", "    if (enabled) {\n    typedef struct FldFrameLine")
                  .replace("    } FldFrameLine;", "    } FldFrameLine;\n    }"),
        ):
            with self.subTest(source=text):
                self.assertEqual(self.hits(text), [])

    def test_supports_the_named_payload_and_two_named_components(self):
        line_type = "RwV3d start; RwV3d end;"
        payload = ("typedef struct FldFrameLine { " + line_type + " } FldFrameLine;\n"
                   + self.legacy_payload.replace("struct { " + line_type + " } line;", "FldFrameLine line;"))
        callback = self.legacy_atomic.replace("RwV3d point[2];", line_type).replace(
            "lineCopy.point[1].x - lineCopy.point[0].x", "lineCopy.end.x - lineCopy.start.x")
        self.assertEqual([addr for _, addr, _, _ in self.hits(payload + callback)], [0x0016B350])

    def test_checked_in_typed_raycasts_and_sphere_copy_are_clean(self):
        relative = "src/Kosaka/Field/k_fldFrame.c"
        path = Path(__file__).resolve().parents[1] / relative
        # Use the real current C, including the tagged sphere-bit transfer.
        hits = {address for _, address, _, _ in findings(path, relative, layout_casts=True)}
        self.assertTrue(hits.isdisjoint({0x0016B350, 0x0016B770, 0x0016A110}))

    def test_positive_cli_finding_is_opt_in_and_never_fails(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            path = root / "src/unit.c"
            path.parent.mkdir()
            path.write_text(self.legacy_payload + self.legacy_atomic, encoding="utf-8")
            with mock.patch("audit_source_plausibility.verify.REPO", root):
                with contextlib.redirect_stdout(io.StringIO()) as out:
                    self.assertEqual(main([str(path)]), 0)
                self.assertIn("0 review sites", out.getvalue())
                with contextlib.redirect_stdout(io.StringIO()) as out:
                    self.assertEqual(main(["--layout-casts", str(path)]), 0)
                self.assertIn("1 layout-cast review sites", out.getvalue())
                self.assertIn("&intersection->t.line", out.getvalue())
                with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as stop:
                    main(["--layout-casts", "--gate-self-cast-macros"])
                self.assertEqual(stop.exception.code, 2)


class SelfCastMacroTests(unittest.TestCase):
    def macro_hits(self, text):
        source = Source(Path("fixture.c"), text.encode("utf-8"))
        return list(self_cast_macros(source))

    def test_direct_calls_with_cast_arguments(self):
        hits = self.macro_hits(
            "#define Normalize(o, i) Normalize((RwV3d *)(o), i)\n"
            "#define Signed(x) (Signed((s32)(x)))\n"
            "#define Const(x) Const((((const struct T * const)(x))))\n"
            '#define Literal() Literal((const char *)"name")\n'
            "#define Nested(a, b) Nested(f(a, b), (u32)(b))\n"
        )
        self.assertEqual([(line, name) for line, name, _ in hits],
                         [(1, "Normalize"), (2, "Signed"), (3, "Const"),
                          (4, "Literal"), (5, "Nested")])

    def test_function_pointer_self_casts_and_line_splicing(self):
        hits = self.macro_hits(
            "#define Thunk(...) \\\n"
            "  ((s32 (*)(void *, s32))Thunk)(__VA_ARGS__)\n"
            "#define Addr(x) (*((void *(*)(int))&Addr))(x)\n"
            "#define CastNext(x) CastNext((u32)(x))\n"
        )
        self.assertEqual(hits, [
            (1, "Thunk", "calls itself through a function-pointer cast"),
            (3, "Addr", "calls itself through a function-pointer cast"),
            (4, "CastNext", "casts arguments to itself"),
        ])

    def test_unrelated_casts_forwarding_and_macros_that_are_not_calls(self):
        self.assertEqual(self.macro_hits(
            "#define Plain(x) Plain(x)\n"
            "#define F(x) Forward((Thing *)(x))\n"
            "#define F(x) OtherF((Thing *)(x))\n"
            "#define F(x) ((s32 (*)(void *))Other)(x)\n"
            "#define F(x) (F(x), Other((Thing *)x))\n"
            "#define F(x) F(Other((Thing *)x))\n"
            "#define F(x) ((Thing *)F(x))\n"
            "#define F(x) (object.F((Thing *)x) + p->F((Thing *)x))\n"
            "#define F(F, x) F((Thing *)x)\n"
            "#define F (x) F((Thing *)(x))\n"
            "#define F(x) F((a * b) + (x))\n"
            "#define F(x) F(x) /* F((Ptr *)x) */\n"
            '#define F(x) "F((Ptr *)x)"\n'
            "/* #define F(x) F((Ptr *)x) */\n"
            "#define F(x) F(x) // \\\n"
            "#define Backslash(x) Backslash((Ptr *)x)\n"
        ), [])

    def test_whole_tree_gate_excludes_vendor_and_generated_files(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            for rel in ("src/cri/vendor.c", "include/rw/vendor.h",
                        "include/cri/cri/vendor.h", "include/cri/recvx-decomp-cri/vendor.h",
                        "src/.scratch.c", "src/output.match.c", "include/cri/ps2/shim.h"):
                path = root / rel
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text("#define F(x) F((s32)(x))\n", encoding="utf-8")
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(gate_self_cast_macros(root), 1)
            self.assertIn("include/cri/ps2/shim.h:1: F: casts arguments to itself", out.getvalue())
            self.assertIn("1 finding(s) in 1 first-party files", out.getvalue())
            (root / "include/cri/ps2/shim.h").write_text("#define T(x) T(x)\n", encoding="utf-8")
            with contextlib.redirect_stdout(io.StringIO()):
                self.assertEqual(gate_self_cast_macros(root), 0)

    def test_missing_or_empty_tree_fails_closed(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            with contextlib.redirect_stderr(io.StringIO()) as err:
                self.assertEqual(gate_self_cast_macros(root), 2)
            self.assertIn("No such file", err.getvalue())
            (root / "src").mkdir()
            (root / "include").mkdir()
            with contextlib.redirect_stderr(io.StringIO()) as err:
                self.assertEqual(gate_self_cast_macros(root), 2)
            self.assertIn("no first-party source files scanned", err.getvalue())

    def test_unreadable_file_fails_closed(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp).resolve()
            (root / "src").mkdir()
            (root / "include").mkdir()
            (root / "src/example.c").touch()
            with mock.patch.object(Path, "read_bytes", side_effect=PermissionError("fixture")):
                with contextlib.redirect_stderr(io.StringIO()) as err:
                    self.assertEqual(gate_self_cast_macros(root), 2)
            self.assertIn("cannot read src/example.c", err.getvalue())

    def test_scoped_gate_cli_is_rejected(self):
        with contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit) as stop:
            main(["--gate-self-cast-macros", "src/file.c"])
        self.assertEqual(stop.exception.code, 2)
