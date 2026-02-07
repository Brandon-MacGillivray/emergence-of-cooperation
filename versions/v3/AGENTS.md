# Repository Guidelines

## Project Structure & Modules
- Source: `*.c`, headers: `*.h` in repo root (e.g., `main.c`, `simulation.c`, `agent.c`, `cell.c`, `csv_utils.c`, `misc_tools.c`).
- Entry point: `main.c` creates and runs a `Simulation` and writes CSV outputs.
- Data artifacts (generated): `data.csv` (agents per cell per cycle), `fire.csv` (fire per cell per cycle), `agents.csv`, `cells.csv`, `agent_maps.csv`, `metadata.csv` in repo root.
- Helper scripts: `compile.sh` builds a `sim` binary on Unix-like systems. A prebuilt `sim.exe` may exist for Windows.

## Build, Run, and Dev
- Unix (gcc/clang): `bash compile.sh`
  - Equivalent: `gcc -std=c11 -O2 -Wall -Wextra -pedantic main.c agent.c cell.c simulation.c csv_utils.c misc_tools.c -o sim`
- Windows (MinGW): `gcc -std=c11 -O2 -Wall -Wextra -pedantic main.c agent.c cell.c simulation.c csv_utils.c misc_tools.c -o sim.exe`
- Run: `./sim` (Unix) or `sim.exe` (Windows). Outputs CSVs listed above in the repo root.
- Clean (Unix): `rm -f sim *.csv`; (Windows PowerShell): `Remove-Item -Force sim.exe, *.csv`

## Coding Style & Naming
- Language: C11 (`-std=c11`). Enable warnings `-Wall -Wextra -pedantic` for local builds.
- Indentation: tabs (width 4). Brace style: same line (K&R).
- Naming: functions/variables `snake_case` (e.g., `agent_create`), types `PascalCase` (e.g., `Agent`, `Cell`), macros `UPPER_SNAKE_CASE` (see `constants.h`).
- Headers: include only what you use; prefer forward declarations in headers and keep implementation in `*.c`.

## Testing Guidelines
- No formal test suite yet. Use smoke tests:
  - Build and run, then verify files exist/non-empty: `data.csv`, `agents.csv`, `cells.csv`, `agent_maps.csv`, `metadata.csv`.
  - Spot-check CSV headers: `head -n 1 agents.csv` → `id,alive,hasWater,currentCellIndex,mate`.
- Optional: add targeted unit tests under a new `tests/` directory using a lightweight C test harness; keep them off by default in `compile.sh`.

## Commit & PR Guidelines
- Use Conventional Commits: `feat:`, `fix:`, `docs:`, `refactor:`, `test:`, `chore:`. Keep subjects ≤ 72 chars.
- PRs must include: concise description, rationale, and before/after notes; link related issues; include build/run notes and any CSV schema changes.
- Keep changes focused; avoid committing generated CSVs or local binaries. Add them to `.gitignore` if needed.

## Security & Configuration
- No secrets or external services. CSVs are generated locally; avoid committing large datasets.
- Use deterministic seeds for reproducible runs when needed (replace `time(NULL)` with a fixed seed during experiments).
