# Fire & Buckets Simulation — Refactored

This refactor applies the reorganization you requested:

- **Cell owns occupancy**: `cell_agent_enter/leave/transfer` and `cell_on_enter` centralize agent–cell rules.
- **Unified movement**: `agent_move(agent, dir)` replaces left/right variants; `agent_step` handles both bucket action + movement with an injectable RNG.
- **Bucket logic lives in Cell**: `cell_try_take_bucket` / `cell_try_place_bucket`.
- **Simulation module**: `simulation.{h,c}` owns the world (`agents`, `cells`) and steps.
- **CSV I/O centralized**: `csv_utils.{h,c}` writes per-cycle rows and end-of-run snapshots.
- **Constants**: `constants.h` defines `FIRE_CELL_INITIAL` and `WATER_CELL_BUCKETS_INFINITY`.
- **Reindexing**: `cell_list_reindex` updates `cellIndex` on cells and agents.

## Build

```bash
cc -std=c11 -O2 -o sim main.c agent.c cell.c simulation.c csv_utils.c misc_tools.c
```

## Run

```
./sim
```

Produces:
- `data.csv` — per-cycle, a row of agent counts per cell.
- `agents.csv` — final agent snapshot.
- `cells.csv` — final cell snapshot.
- `metadata.csv` — last cycle number.

## Notes

- Terrain types are now explicit (`CellType`: WATER, NORMAL, FIRE).
- Entering a FIRE cell kills the agent (`cell_on_enter`).
- Water cells provide infinite buckets.
- Memory ownership: `Simulation` owns agents and cells; `Cell` does **not** own agent objects, only references in its `currentAgents` list.

## Additional Outputs

- `agent_maps.csv` – each agent’s action map per input. Columns: `agent_id,input_index,move,place,pickup,mate`.
- `agents.csv` now includes a `mate` column reflecting the agent’s mating intent at snapshot time.
