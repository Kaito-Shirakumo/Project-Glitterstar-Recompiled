# Project Glitterstar (v0.5-beta.1)

**Paper Mario: Sticker Star (PMSS Recompiled)** — An experimental native PC port (static recompilation) of *Paper Mario: Sticker Star* for Windows, built out of boredom in my free time.

---

## About This Project

This is my **very first coding/recompilation project**! I got bored in my spare time and wanted to see if it was possible to adapt the existing **XY Project** (the 3DS static recompilation framework originally created for *Pokémon X/Y*) to run *Paper Mario: Sticker Star* natively on PC. 

With the help of **OpenAI Codex**, I tinkered around, adapted the runtime, fixed game-specific crashes, and built a standalone launcher — and this is the result!

Since this was made just for fun as a hobby experiment, **everyone is more than welcome to fork, improve, expand, or use this repository as a base for their own 3DS recompilation projects.**

---

## Features

* **Standalone Launcher (`Project Glitterstar.exe`):** Launches directly into the built-in menu with custom branding and icon.
  **Display & Window Scaling:** Supports window/output scaling presets for **1080p, 1440p, and 4K** *(note: true internal 3D PICA200 resolution upscaling is not implemented yet, so the game still renders at native 3DS resolution)*.
* **Custom Controller Support (PS5 DualSense / XInput):**
  * **L2 / R2:** Mapped to 3DS `L` and `R` shoulder buttons.
  * **Right Analog Stick:** Moves the touchscreen crosshair cursor.
  * **L1:** Triggers touchscreen tap/click.
  * **L3:** Toggles touchscreen overlay visibility.
  * **R1:** Toggles `2x` fast-forward speed.
* **Gameplay Fixes:** Fixed the 0 FPS softlock when receiving the Sticker Album and the crash when Paperizing (`Y` button).

---

## Known Issues (v0.5-beta.1)

* **Sticker Peeling Glitch:** When grabbing and peeling stickers off walls (`A` button), background textures temporarily turn solid cyan/green and the framerate briefly spikes until the peel animation completes.
* **Pale "Thing" Stickers:** Certain Thing stickers (such as the Scissors) appear slightly washed-out on the bottom touchscreen.
* **Platform Support:** Currently tested and built for **Windows** only.
* **Native 3D Resolution:** True internal PICA200 resolution upscaling is not implemented yet — the resolution options currently only scale the output window.

---

## How to Use (Legal Notice)

**This repository does NOT contain any copyrighted Nintendo files, ROMs, keys, or game assets.** You must provide your own legally dumped, decrypted copy of *Paper Mario: Sticker Star* (`.cci` / `.3ds`, Title ID: `00040000000A5F00`).

1. Download the latest release (`Project-Glitterstar-v0.5-beta.1-Windows.zip`) from the **Releases** tab and extract it.
2. Run **`Project Glitterstar.exe`**.
3. Select your own decrypted *Paper Mario: Sticker Star* ROM file when prompted to compile and launch the game.

---

## Credits & Acknowledgements

* **XY Project:** Huge thanks and full credit to the creators of the original **XY Project** 3DS static recompilation framework, which made this experiment possible in the first place.
* **OpenAI Codex:** Used as an AI coding assistant to adapt the codebase, debug runtime logs, and build the launcher.
* 
