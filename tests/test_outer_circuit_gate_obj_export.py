import json
import tempfile
import unittest
from pathlib import Path

from tools.export_scene_obj import export_scene

SCENE = Path(__file__).parents[1] / "game/content/modules/outer_circuit_gate.scene.json"

class OuterCircuitGateObjExportTests(unittest.TestCase):
    def test_export_emits_mesh_materials_and_camera_metadata(self):
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory) / "outer_circuit_gate.obj"
            vertices, size = export_scene(SCENE, output)
            text = output.read_text(encoding="utf-8")
            self.assertGreater(vertices, 100)
            self.assertGreater(size, 1000)
            self.assertIn("g ground_plane", text)
            self.assertIn("g calibrator_marble_spawn", text)
            self.assertIn("g outer_gate_exit_iris", text)
            self.assertTrue(output.with_suffix(".mtl").exists())
            camera = json.loads(output.with_suffix(".camera.json").read_text(encoding="utf-8"))
            self.assertEqual(camera["profile"], "human-eye")
            self.assertEqual(camera["rendering_status"], "metadata-only-no-engine-rhi-bound")

    def test_export_is_deterministic(self):
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory) / "outer_circuit_gate.obj"
            export_scene(SCENE, output)
            first_obj = output.read_bytes()
            first_mtl = output.with_suffix(".mtl").read_bytes()
            first_camera = output.with_suffix(".camera.json").read_bytes()
            export_scene(SCENE, output)
            self.assertEqual(first_obj, output.read_bytes())
            self.assertEqual(first_mtl, output.with_suffix(".mtl").read_bytes())
            self.assertEqual(first_camera, output.with_suffix(".camera.json").read_bytes())

if __name__ == "__main__":
    unittest.main()
