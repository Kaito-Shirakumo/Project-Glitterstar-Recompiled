<<<<<<< Updated upstream
"""Hidden Windows bootstrap for Project Glitterstar.

The only user-facing window is the Paper Mario runtime menu. This process
keeps the bundled Python runner alive until the game exits, without a console.
"""
=======
"""Hidden Windows bootstrap for Project Glitterstar."""
>>>>>>> Stashed changes
import os
import subprocess
import sys
from pathlib import Path


ROOT = Path(sys.executable).resolve().parent if getattr(sys, "frozen", False) else Path(__file__).resolve().parents[1]
PYTHON = ROOT / "ferramentas" / "python" / "python.exe"
RUNNER = ROOT / "tools" / "jogar.py"
<<<<<<< Updated upstream
ROM = ROOT / "Paper Mario - Sticker Star (Europe) (En,Fr,De,Es,It)-decrypted.cci"


def main():
    missing = [p for p in (PYTHON, RUNNER, ROM) if not p.is_file()]
    if missing:
        # A GUI error is preferable to a silent no-op if the standalone folder
        # was moved incompletely. MessageBoxW does not create a console/window.
=======


def main():
    missing = [p for p in (PYTHON, RUNNER) if not p.is_file()]
    if missing:
>>>>>>> Stashed changes
        import ctypes
        ctypes.windll.user32.MessageBoxW(0, "Project Glitterstar files are missing:\n" + "\n".join(map(str, missing)),
                                         "Project Glitterstar", 0x10)
        return 2
<<<<<<< Updated upstream
    env = os.environ.copy()
    # Sticker Star's effect and peel transitions must stay on the native 30 FPS path.
    env.pop("FPS", None)
    env.pop("FPS60_TESTE", None)
    env.update({
        "IDIOMA": "en",
        "IDIOMA_JOGO": "en",
        "JOGO_TITULO": "Paper Mario: Sticker Star",
        "MENU": "1",
        "PROJECT_NAME": "Project Glitterstar",
        "PYTHONUTF8": "1",
    })
    log_path = ROOT / "Project_Glitterstar.log"
    with log_path.open("w", encoding="utf-8", errors="replace") as log:
        result = subprocess.run([str(PYTHON), str(RUNNER), str(ROM)], cwd=ROOT, env=env,
=======

    env = os.environ.copy()
    env.update({"LANCADOR": "1", "PROJECT_NAME": "Project Glitterstar", "PYTHONUTF8": "1"})
    log_path = ROOT / "Project_Glitterstar.log"
    with log_path.open("w", encoding="utf-8", errors="replace") as log:
        result = subprocess.run([str(PYTHON), str(RUNNER)], cwd=ROOT, env=env,
>>>>>>> Stashed changes
                                stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT,
                                creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    if result.returncode not in (0, 78):
        import ctypes
        ctypes.windll.user32.MessageBoxW(0, f"The game could not start (exit code {result.returncode}).\nSee:\n{log_path}",
                                         "Project Glitterstar", 0x10)
    return result.returncode


if __name__ == "__main__":
    raise SystemExit(main())
