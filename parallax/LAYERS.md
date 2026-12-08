# 7 Parallax Layers — City of the Eye
**Source contracts:** ParallaxForge-V2 (L0–L6 published factors)

| Layer | Name                        | p_x / p_y   | Content                                                      | Notes                  |
|-------|-----------------------------|-------------|--------------------------------------------------------------|------------------------|
| L0    | Deep Void / Optical Sky     | 0.00 / 0.00 | Infinite cold cyan void + distant fractured Eye of Horus     | Static                 |
| L1    | Far Algebraic Mist          | 0.05 / 0.02 | Slow-moving equation fog + sparse luminous particles         | Very slow              |
| L2    | Distant Circuit Mountains   | 0.12 / 0.04 | Massive frozen SoC ridges and hierarchical chip ranges       |                        |
| L3    | Mid-City Colonnades         | 0.25 / 0.08 | Solomon’s Porch repeating structures + residual warmth       |                        |
| L4    | Active Districts            | 0.45 / 0.15 | Living streets, Interer activity, glowing embeddings         |                        |
| L5    | Gameplay Plane              | 1.00 / 1.00 | Player, enemies, interactables, calibration points           | 1:1                    |
| L6    | Foreground Frame / HUD      | 1.45 / 1.30 | Optical vignette, lens cracks, damage overlays               | Fastest                |

## Mathematical Contracts (ParallaxForge-V2)

- Horizontal tiling uses positive periodic wrap: `W(o, T)`
- Camera offset: `offset = -p * camera`
- Sampling direction: `screen - offset`
- Pixel snap enabled on L5 and L6
- Beer-Lambert relative haze applied only on L1–L4
- L6 remains clean (HUD / vignette)

## State-Driven Modulation

| Game State                  | Layer Response                                      |
|-----------------------------|-----------------------------------------------------|
| Host Integrity high         | Slightly more gold on L3–L4                         |
| Host Integrity low          | Heavier desaturation + faster L1 mist               |
| Porch Circuit vitality high | More warm animated sprites on L3–L4                 |
| Porch Circuit vitality low  | Sprites desaturate / go quiet                       |
| Sphinx-music active         | Visible harmonic geometry across L2–L5              |
