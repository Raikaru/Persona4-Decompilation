import contextlib
import io
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_rw_slots as audit


class RenderWareSlotCensusTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory())).resolve()
        self.write("config/symbol_data_addrs.txt", "rwGlobals = 0x008872d8; // type:data\n")

    def write(self, relative, text):
        path = self.root / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
        return path

    def hits(self, source):
        path = self.write("src/fixture.c", source)
        return list(audit.findings(path, "src/fixture.c"))

    def test_named_and_raw_ring_green_paths_are_distinct(self):
        # Exact positive shapes from primitive.c and
        # primitive_inferred_0045fbe0.c at ring green.
        sites = self.hits(
            "extern RwRenderStateSetFunc D_00887300[4];\n"
            "// FUN_0045F0B0\n"
            "void primQuad3D(void) {\n"
            "    zBufferNear = rwGlobals.device.zBufferNear;\n"
            "    setRenderState = &rwGlobals.device.setRenderState;\n"
            "    rwGlobals.device.fpIm2DRenderPrimitive(rwPRIMTYPETRISTRIP, vertices, 4);\n"
            "}\n"
            "// FUN_0045FBE0\n"
            "void primCircleLine3D(void) {\n"
            "    farDepth = rwGlobals.device.zBufferNear;\n"
            "    depthScale = rwGlobals.device.zBufferFar;\n"
            "    D_00887304[0](state->state, &savedStates[stateIndex]);\n"
            "    D_00887300[0](state->state, state->val);\n"
            "    rwGlobals.device.fpIm2DRenderPrimitive(rwPRIMTYPEPOLYLINE, (RwIm2DVertex *)vertices, 21);\n"
            "}\n"
        )
        self.assertEqual([(s.kind, s.slot.name, s.line, s.owner) for s in sites], [
            ("raw-file-extern", "setRenderState", 1, None),
            ("named-depth-reference", "zBufferNear", 4, 0x0045F0B0),
            ("named-address-capture", "setRenderState", 5, 0x0045F0B0),
            ("named-direct-call", "fpIm2DRenderPrimitive", 6, 0x0045F0B0),
            ("named-depth-reference", "zBufferNear", 10, 0x0045FBE0),
            ("named-depth-reference", "zBufferFar", 11, 0x0045FBE0),
            ("raw-direct-call-[0]", "getRenderState", 12, 0x0045FBE0),
            ("raw-direct-call-[0]", "setRenderState", 13, 0x0045FBE0),
            ("named-direct-call", "fpIm2DRenderPrimitive", 14, 0x0045FBE0),
        ])
        self.assertEqual(sites[-1].slot.address, 0x00887310)

    def test_nonzero_index_declarations_and_base_references_are_not_calls(self):
        sites = self.hits(
            "// FUN_001B6AB0\n"
            "void btlMainDrawSkyOverlay(void)\n"
            "{\n"
            "    extern void (*D_00887300[])(u32 state, u32 value);\n"
            "    ((void (*)(u32, u8 *, u32))D_00887300[4])(4, (u8 *)&buf, 4);\n"
            "    draw = (BtlPanelPrimitiveDispatch *)D_00887310;\n"
            "    z = D_008872F8_abs[0];\n"
            "    D_00887310[0](5, vertices, vertex);\n"
            "    z += DAT_008872fc[0];\n"
            "}\n"
        )
        self.assertEqual([s.kind for s in sites], [
            "raw-block-extern", "raw-other-reference", "raw-other-reference",
            "raw-depth-reference-[0]", "raw-direct-call-[0]", "raw-depth-reference-[0]",
        ])
        self.assertEqual(sites[3].slot.name, "zBufferFar")
        self.assertEqual(sites[-1].slot.name, "zBufferNear")

    def test_macros_neighboring_addresses_comments_and_member_shadows_are_not_calls(self):
        # k_spipe.c uses the SDK-like spelling via a literal-address macro;
        # this narrow census does not expand macros or infer from a name.
        self.assertEqual(self.hits(
            "/* rwGlobals.device.fpIm2DRenderPrimitive lives at 0x00887310. */\n"
            "#define RwIm2DRenderPrimitive(p, v, n) \\\n"
            "    (*(s32 (**)(s32, void*, s32))0x00887310)((p), (v), (n))\n"
            "#define RAW(p) D_00887310[0](p, v, n)\n"
            "// FUN_0045FBE0\n"
            "void render(void) {\n"
            "    RwIm2DRenderPrimitive(4, vertices, 4);\n"
            "    RwCameraFrustumTestSphere(D_008872E0.camera, &sphere);\n"
            "    D_0088731C[0](4, vertices, 4);\n"
            "    D_00887310_backup[0](4, vertices, 4);\n"
            "    work . rwGlobals.device.fpIm2DRenderPrimitive(4, vertices, 4);\n"
            "    work->D_00887310[0](4, vertices, 4);\n"
            "    // D_00887310[0](4, vertices, 4);\n"
            '    const char *s = "D_00887310[0](4, vertices, 4)";\n'
            "}\n"
        ), [])

    def test_only_claimed_known_active_first_party_bodies_own_calls(self):
        sites = self.hits(
            "// FUN_0045F0B0\n"
            "void known(void) {\n"
            "#ifdef NON_MATCHING\n"
            "    D_00887310[0](0, 0, 0);\n"
            "#elif !defined(NON_MATCHING)\n"
            "    D_00887300[0](1, 0);\n"
            "#else\n"
            "    D_00887304[0](1, 0);\n"
            "#endif\n"
            "#if PLATFORM\n"
            "    D_00887310[0](0, 0, 0);\n"
            "#endif\n"
            "}\n"
            "void unmarked(void) { D_00887310[0](0, 0, 0); }\n"
            "// FUN_0038F990\n"
            "void mixed_vendor(void) { D_00887310[0](0, 0, 0); }\n"
            "// FUN_0045FBE0 NONMATCHING\n"
            "#ifdef NON_MATCHING\n"
            "void near(void) { D_00887310[0](0, 0, 0); }\n"
            "#else\n"
            'INCLUDE_ASM("asm/fallback", near);\n'
            "#endif\n"
        )
        self.assertEqual([(s.kind, s.line, s.owner) for s in sites],
                         [("raw-direct-call-[0]", 6, 0x0045F0B0)])

    def test_excludes_path_classified_vendors_and_generated_sources(self):
        source = ("// FUN_0045F0B0\n"
                  "void fake(void) { D_00887300[0](1, 0); }\n")
        for path in ("src/local.c", "src/.scratch.c", "src/probe.match.c", "src/cri/c.c",
                     "src/renderware/rw.c", "src/rw/rw.c", "src/sce/sdk.c", "src/middleware/m.c",
                     "include/test.h"):
            self.write(path, source)
        searched, sites = audit.census(self.root, [])
        self.assertEqual(searched, ["src/local.c"])
        self.assertEqual([site.path for site in sites], ["src/local.c"])

    def test_base_drift_refuses_to_relabel_symbols(self):
        self.write("config/symbol_data_addrs.txt", "rwGlobals = 0x00960070; // wrong build\n")
        with self.assertRaisesRegex(ValueError, "expected one rwGlobals at 0x008872D8"):
            audit.validate_base(self.root)

    def test_reports_are_nonfailing_and_count_functions_not_references(self):
        path = self.write("src/fixture.c",
                          "// FUN_0045F0B0\n"
                          "void owner(void) {\n"
                          "    D_00887300[0](1, 0); D_00887300[0](2, 0);\n"
                          "}\n")
        out = io.StringIO()
        with patch.object(audit.verify, "REPO", self.root), contextlib.redirect_stdout(out):
            self.assertEqual(audit.main(["--details", str(path)]), 0)
        self.assertIn("raw-direct-call-[0]: 2", out.getvalue())
        self.assertIn("raw-direct-call-[0] callers: 1 functions across 1 files", out.getvalue())
        self.assertIn("src/fixture.c:3: raw-direct-call-[0]", out.getvalue())

    def test_rejects_non_c_or_out_of_tree_arguments(self):
        outside = self.write("include/test.h", "void no(void);\n")
        with self.assertRaisesRegex(ValueError, "not a C source file under src/"):
            audit.census(self.root, [outside])


if __name__ == "__main__":
    unittest.main()
