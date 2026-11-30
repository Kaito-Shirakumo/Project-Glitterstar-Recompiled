"""Hidden Windows bootstrap for Project Glitterstar."""
import os
import subprocess
import sys
from pathlib import Path


ROOT = Path(sys.executable).resolve().parent if getattr(sys, "frozen", False) else Path(__file__).resolve().parents[1]
PYTHON = ROOT / "ferramentas" / "python" / "python.exe"
RUNNER = ROOT / "tools" / "jogar.py"


def main():
    missing = [p for p in (PYTHON, RUNNER) if not p.is_file()]
    if missing:
        import ctypes
        ctypes.windll.user32.MessageBoxW(0, "Project Glitterstar files are missing:\n" + "\n".join(map(str, missing)),
                                         "Project Glitterstar", 0x10)
        return 2

    env = os.environ.copy()
    env.update({"LANCADOR": "1", "PROJECT_NAME": "Project Glitterstar", "PYTHONUTF8": "1"})
    log_path = ROOT / "Project_Glitterstar.log"
    with log_path.open("w", encoding="utf-8", errors="replace") as log:
        result = subprocess.run([str(PYTHON), str(RUNNER)], cwd=ROOT, env=env,
                                stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT,
                                creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))
    if result.returncode not in (0, 78):
        import ctypes
        ctypes.windll.user32.MessageBoxW(0, f"The game could not start (exit code {result.returncode}).\nSee:\n{log_path}",
                                         "Project Glitterstar", 0x10)
    return result.returncode


if __name__ == "__main__":
    raise SystemExit(main())
