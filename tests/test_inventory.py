import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from inventory import declarations
ROOT = Path(__file__).resolve().parents[1]
class InventoryTests(unittest.TestCase):
    def test_real_public_boundary_excludes_embedded_implementation(self):
        entries = declarations((ROOT / "third_party/miniaudio/miniaudio.h").read_text(encoding="utf-8"))
        names = {entry["upstream"] for entry in entries}
        self.assertIn("ma_engine_init", names)
        self.assertIn("ma_device_init", names)
        self.assertIn("ma_decoder_read_pcm_frames", names)
        self.assertIn("ma_node_attach_output_bus", names)
        self.assertFalse(any(name.startswith("ma_dr_") for name in names))
        self.assertEqual(len(names), len(entries))
        self.assertGreater(len(names), 800)
    def test_comments_cannot_create_phantom_symbols(self):
        source = "/* MA_API int ma_fake(void); */\nMA_API ma_result ma_real(int value);\n#endif  /* miniaudio_h */\nMA_API int ma_private(void);"
        self.assertEqual([entry["upstream"] for entry in declarations(source)], ["ma_real"])
if __name__ == "__main__":
    unittest.main()
