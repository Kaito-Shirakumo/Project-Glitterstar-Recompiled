<<<<<<< Updated upstream
# Project Glitterstar ? Paper Mario: Sticker Star port notes

## Project separation

1. Keep only the adapted runtime, recompiler, build tools, dependencies, CCI, and `00040000000a5f00` build under `PMST`.
2. Provide a branded GUI launcher and a direct `jogo.exe` launcher.
3. Restore the source XY project files from its supplied kernel-fix archive after the PMST copy is verified.

## Port and freeze work

1. Read the CCI ExHeader, ExeFS code, RomFS layout, and CRO inventory.
2. Adapt the static recompiler to the target ExHeader memory layout and European CFG region.
3. Build and run the title; inspect the runtime log at the reproducible freeze.
4. Fix the recompiler path reported by the log, rebuild `jogo.exe`, then verify that frames continue past the former freeze point.

## Freeze diagnosis

The latest log shows thread 0 stopped advancing at game frame 20,589 with its translated PC at `0x0025efb8`. No FS, touch, or DSP request was active. The call chain reaches an ARM `LDRLO pc, [pc, r0, lsl #2]` switch table in `F_00222cd4`. The recompiler's jump-table recognizer only checked 4 and 8 bytes back for the guarding `CMP`; this binary schedules three floating-point instructions between them, so the table became a computed call into the interpreter. The PMST recompiler now searches the nearby block for the matching index-register comparison.


## Verification

The rebuilt game continued rendering through frame 23,400, past the former frame 20,589 freeze. The log showed 119.7 screen transfers per second and no fallback call to the affected switch table. The visible game window remained responsive. The two batch files in the PMST root provide the GUI and direct executable launch paths.
=======
# Project Glitterstar ? Paper Mario: Sticker Star port notes

## Project separation

1. Keep only the adapted runtime, recompiler, build tools, dependencies, CCI, and `00040000000a5f00` build under `PMST`.
2. Provide a branded GUI launcher and a direct `jogo.exe` launcher.
3. Restore the source XY project files from its supplied kernel-fix archive after the PMST copy is verified.

## Port and freeze work

1. Read the CCI ExHeader, ExeFS code, RomFS layout, and CRO inventory.
2. Adapt the static recompiler to the target ExHeader memory layout and European CFG region.
3. Build and run the title; inspect the runtime log at the reproducible freeze.
4. Fix the recompiler path reported by the log, rebuild `jogo.exe`, then verify that frames continue past the former freeze point.

## Freeze diagnosis

The latest log shows thread 0 stopped advancing at game frame 20,589 with its translated PC at `0x0025efb8`. No FS, touch, or DSP request was active. The call chain reaches an ARM `LDRLO pc, [pc, r0, lsl #2]` switch table in `F_00222cd4`. The recompiler's jump-table recognizer only checked 4 and 8 bytes back for the guarding `CMP`; this binary schedules three floating-point instructions between them, so the table became a computed call into the interpreter. The PMST recompiler now searches the nearby block for the matching index-register comparison.


## Verification

The rebuilt game continued rendering through frame 23,400, past the former frame 20,589 freeze. The log showed 119.7 screen transfers per second and no fallback call to the affected switch table. The visible game window remained responsive. The two batch files in the PMST root provide the GUI and direct executable launch paths.
>>>>>>> Stashed changes
