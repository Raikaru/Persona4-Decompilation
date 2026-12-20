from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from audit_function_names import Claim, collect, collisions


class FunctionNameAuditTests(unittest.TestCase):
    def test_distinguishes_addresses_and_orders_evidence(self):
        a = Claim("same", 0x00194FF0, "src/a.c", 1)
        b = Claim("same", 0x00195010, "src/b.c", 3)
        c = Claim("same", a.address, "src/other.c", 2)
        d = Claim("different", a.address, "src/other.c", 4)
        self.assertEqual(collisions([d, c, a]), {})
        self.assertEqual(collisions([b, c, d, a]), {"same": [a, c, b]})

    def test_scan_uses_marker_scope(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / "src"
            src.mkdir()
            (src / "existing.c").write_text(
                '// FUN_00194FF0\nint live(void) { return 1; }\n'
                '// FUN_00195010 NONMATCHING\nint near(void) { return 2; }\n'
                '// FUN_00195100\nINCLUDE_ASM("asm/a", fallback);\n'
                'int unmarked(void) { return 3; }\n', encoding="utf-8"
            )
            (src / ".scratch.c").write_text(
                '// FUN_00194FF0\nint scratch(void) { return 1; }\n', encoding="utf-8"
            )
            (src / "cri").mkdir()
            (src / "cri" / "vendor.c").write_text(
                '// FUN_00194FF0\nint vendor(void) { return 1; }\n', encoding="utf-8"
            )
            self.assertEqual(collect(root), [Claim("live", 0x00194FF0, "src/existing.c", 1)])
