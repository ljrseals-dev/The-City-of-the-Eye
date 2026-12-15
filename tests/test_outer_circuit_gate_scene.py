import json
import tempfile
import unittest
from pathlib import Path
from tools.validate_scene import validate

SCENE = Path(__file__).parents[1] / "game/content/modules/outer_circuit_gate.scene.json"

class OuterCircuitGateSceneTests(unittest.TestCase):
    def test_authored_scene_validates(self):
        self.assertEqual(validate(SCENE), [])

    def test_duplicate_collider_ids_are_rejected(self):
        data = json.loads(SCENE.read_text(encoding="utf-8"))
        data["circle_obstacles"][0]["id"] = data["rectangles"][0]["id"]
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "scene.json"
            path.write_text(json.dumps(data), encoding="utf-8")
            self.assertTrue(any("duplicated" in error for error in validate(path)))

    def test_out_of_bounds_collider_is_rejected(self):
        data = json.loads(SCENE.read_text(encoding="utf-8"))
        data["circle_obstacles"][0]["center"] = [0.1, 0.1]
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "scene.json"
            path.write_text(json.dumps(data), encoding="utf-8")
            self.assertTrue(any("exceeds world bounds" in error for error in validate(path)))

if __name__ == "__main__":
    unittest.main()
