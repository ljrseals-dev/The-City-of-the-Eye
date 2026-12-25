# Play the Outer Circuit Gate

This is the first playable, offline 2D vertical slice of City of the Eye. It uses the authored Outer Circuit Gate scene data and a deterministic fixed-step marble simulation. It does not claim to be the final 3D presentation.

## Launch

Serve the repository root with any static file server (ES modules and JSON fetch require HTTP):

```bash
python3 -m http.server 8000
```

Open `http://localhost:8000/play/`. No package installation, account, network service, or telemetry is required.

## Controls

- WASD or arrow keys: steer the marble.
- Touch controls are provided below the playfield.
- Reach the gold iris to complete the gate.
- Avoid the red fracture seams. Three integrity units are available.
- Press R or use Restart to reset the calibration.

## Determinism and tests

The simulation advances at 100 Hz with explicit seed state and deterministic inputs. Run the runtime tests with Node.js 20 or later:

```bash
node --test play/tests/runtime.test.mjs
```

The test suite exercises movement, collision, hazard loss, goal completion, restart, and deterministic replay against the actual runtime module.
