from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from audit_source_plausibility import findings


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
