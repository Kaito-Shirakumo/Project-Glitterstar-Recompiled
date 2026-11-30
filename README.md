# Project Glitterstar (v0.6-beta.1)

**Paper Mario: Sticker Star (PMSS Recompiled)** — An experimental native PC port (static recompilation) of *Paper Mario: Sticker Star* for Windows, built out of boredom in my free time.

## About This Project

This is my very first coding/recompilation project! I got bored in my spare time and wanted to see if it was possible to adapt the existing XY Project (the 3DS static recompilation framework originally created for *Pokémon X/Y*) to run *Paper Mario: Sticker Star* natively on PC.

With the help of OpenAI Codex, I tinkered around, adapted the runtime, fixed game-specific crashes and PICA200 rendering issues, and built a standalone fullscreen launcher — and this is the result!

Since this was made just for fun as a hobby experiment, everyone is more than welcome to fork, improve, expand, or use this repository as a base for their own 3DS recompilation projects.

## Features

* **Standalone Fullscreen Launcher (`Project Glitterstar.exe`):** Launches directly into the built-in fullscreen menu (`PMSS Recompiled`) with language selection, drag-and-drop `.cci`/`.3ds` ROM setup, and a live compilation progress bar.
* **True 1080p / 1440p / 4K Internal Resolution Scaling:** Upscaled 3D rendering (`5x` 1080p, `6x` 1440p, `9x` 4K) via the PICA200 OpenGL render-target & `GX_DisplayTransfer` pipeline.
* **Custom Controller Support (PS5 DualSense / XInput):**
  * `L2 / R2`: Mapped to 3DS `L` and `R` shoulder buttons.
  * `Right Analog Stick`: Moves the touchscreen crosshair cursor.
  * `L1`: Triggers touchscreen tap/click.
  * `L3`: Toggles touchscreen overlay visibility.
  * `R3`: Toggles 2x fast-forward speed.
* **Gameplay & Graphics Fixes:** Fixed the 0 FPS softlock when receiving the Sticker Album, the crash when Paperizing (`Y` button), and the PICA200 TEV combiner cyan/green discoloration during sticker peeling.

## Known Issues (v0.6-beta.1)

* **Pale "Thing" Stickers:** Certain Thing stickers (such as the Scissors) may appear slightly washed out on the bottom touchscreen.
* **Platform Support:** Currently tested and built for Windows x64 only.
* **ROM Requirement:** Keep your decrypted `.cci`/`.3ds` ROM file at its selected location, as the game streams its RomFS assets directly from it.
## Tested On (Developer System Specs)

* **OS:** Windows 11 (64-bit)
* **CPU:** AMD Ryzen 9 7950X3D
* **RAM:** 32 GB Corsair Vengeance DDR5-6000 MT/s
* **GPU:** AMD Radeon RX 9070 XT
