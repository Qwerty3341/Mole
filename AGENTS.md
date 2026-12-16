# AGENTS.md

## Scope
- Small C (Linux) CLI project (`mole`): a fastfetch-like system info table. No CI, no package manager, no test runner configured.

## Build / run (verified)
- `make` — builds `./mole` via `gcc` using flags from `compile_flags.txt` (`-Iinclude -Wall -Wextra -Werror`).
- `make run` — builds then runs `./mole`.
- `make clean` — removes `./mole`.
- There is no lint/typecheck/test target. Treat a clean `make` (warnings are errors) as the main verification step.
- `compile_flags.txt` is a build input (read by `Makefile`); keep it in sync with real include/flag needs.

## Code layout / wiring
- Entry: `main.c` -> `mole()` (`src/mole.c`).
- Current runtime path is narrow: `mole()` only calls `make_table()` (`src/utils/table.c`), which renders static headers/rows from `include/table_info.h` (mostly placeholders; it does not yet print collected metrics).
- Data collectors exist as separate modules: `src/os_info.c`, `src/ram.c`, `src/resources.c`, `src/net.c`, `src/cpu_gpu.c` (+ headers in `include/`). `src/utils/data_calculator.c` exists but is not wired into the table.
- `Makefile` compiles `main.c` + `src/*.c` + `src/utils/*.c` only. New `.c` files placed there are picked up automatically; deeper subdirs are not.

## Repo-specific conventions / gotchas
- Public structs/function declarations live in `include/*.h`; code includes them as `<...h>` (relies on `-Iinclude`).
- `src/os_info.c` reads `/etc/os-release` and counts packages by enumerating `/var/lib/pacman/local` (Pacman/Arch-specific). On non-Arch systems or missing dir it prints a perror and returns 0.
- `src/ram.c` reads `/proc/meminfo` and stores values in kB (as reported by the kernel). `src/resources.c` uses `statvfs("/")` and stores byte counts.
- `src/net.c` currently hardcodes interface `"wlp1s0"` and only populates IP (upload/download not implemented).
- `tests/` contains standalone manual C snippets (`test_read_file.c`, `test_file_size.c`) that reference APIs/files not present in the current tree; they are not built by `make` and should not be assumed working.
- `.gitignore` ignores built binaries (`mole`, `t`) and `.cache/`; do not commit build artifacts.
- `README.md` is minimal and slightly stale; prefer `Makefile`/source for behavior.
