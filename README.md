# Hexcore — Arcane Series Rotating Bust Showcase

This repository contains the Hexcore rotating bust project from the *Arcane* series: a rotating display table paired with a Hexcore bust model and Arduino control.

Purpose
- Provide 3D printable parts, assembled completed prints, and an Arduino sketch to run a rotating showcase for the `Hexcore` bust.
- The Arduino sketch uses a 28BYJ-48 stepper motor (with ULN2003 driver) and four LEDs to indicate/display the front position.

Contents
- `Arduino_Rotating_Table/` — Arduino sketch and wiring README for the rotating table.
- `Hexcore-3D-Model/` — source 3D models and STL files for the Hexcore parts.
- `Rotating Table/` — CAD and model files for the rotating table (STL, STEP).
- `Assembly.3mf`, `HexCore.3mf`, `HexCoreBust.3mf` — original 3MF model files.
- `completed_*.3mf` — exported completed print files.

Quick start
1. Review wiring in `Arduino_Rotating_Table/README.md`.
2. Upload `RotatingTable.ino` to an Arduino (Uno or similar) and connect the 28BYJ-48 via ULN2003.
3. 3D print required parts from the `Hexcore-3D-Model` and `Rotating Table` folders.

Notes
- This project targets physical showcase builds for the Arcane Hexcore bust; adapt steps-per-rev or pin mappings in the sketch to your hardware.

License
- Include a license file if you wish; otherwise the repository currently has no explicit license.

Suggested GitHub description
- Rotating showcase bust for Arcane "Hexcore" series — 3D models + Arduino control (28BYJ-48)
