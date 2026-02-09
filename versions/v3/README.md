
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
