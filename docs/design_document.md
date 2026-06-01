# Design Document — Wildfire Spread Simulator

# 1. Architecture Overview

The project is divided into four layers:

1. **Core simulation layer**: `Cell`, `Grid`, `FireSimulator`, `Firefighter`, and `Coordinate`.
2. **Custom data structure layer**: `TerrainGraph`, `Queue`, and `LinkedList`.
3. **Utility layer**: `FileReader` for reading input data from the `data/` directory.
4. **Frontend layer**: `frontend/index.html`, `frontend/style.css`, and `frontend/script.js` visualize the simulation grid.

The C++ backend reads `data/input_sample.json`, builds a terrain graph, runs the wildfire simulation, and writes `frontend/state.json`. The browser frontend loads this state file and renders a color-coded grid.

# 2. Module Descriptions

# Cell
Represents one terrain cell. It stores coordinates, fuel type, elevation, burn state, and burn age.

# TerrainGraph
The main terrain storage structure. Each terrain cell is a graph node. Adjacent cells are stored through pointer-based linked neighbor lists.

# Grid
A wrapper around `TerrainGraph`. It provides coordinate-based access, wind settings, printing, and JSON state export.

# FireSimulator
Runs one simulation step using a custom linked `Queue<Coordinate>`. It calculates fire spread using fuel type, wind direction, wind speed, and slope.

# Firefighter
Represents a firefighting crew. It can suppress an active fire or create a firebreak.

# Frontend
Displays the backend-generated state as a web grid. It also includes fallback browser-side controls for demonstration.

# 3. Data Structure Choices

# TerrainGraph — Graph Category
Chosen because the terrain is naturally a graph: every cell is a node and neighbor relationships are edges. The implementation is pointer-based and uses linked adjacency lists.

# Queue — Linear Category
Chosen for BFS-style wildfire frontier processing. Burning cells are enqueued and processed step by step.

# LinkedList — Linear Utility Structure
Included as an additional custom pointer-based linear structure for simple sequential storage.

# 4. Algorithm Explanation

# Fire Spread Algorithm
For each step:

1. Scan the grid and enqueue all currently burning cells.
2. Process exactly that many burning cells so newly ignited cells do not spread in the same step.
3. For each neighbor, compute a spread score.
4. Ignite the neighbor if the score is high enough.
5. Age the original burning cells.

Spread score:

```text
spreadScore = fuelScore + windBonus + slopeBonus
```

Fuel scores:

```text
forest = 4
grassland = 2
shrub = 3
rock = cannot burn
```

Wind and slope increase the score. Firebreak, rock, burned-out, and already-burning cells cannot be ignited.

# 5. Complexity

Let `V` be the number of cells and `E` be the number of adjacency links.

- Building graph: `O(V + E)`
- One simulation step: `O(V + F * d)`, where `F` is the number of burning cells and `d` is max neighbor count.
- Coordinate lookup in the linked graph: `O(V)` because storage is pointer-linked rather than array-indexed.

# 6. Design Decisions

- The grid is stored as a pointer-based graph instead of an array to satisfy the data structure requirement.
- A deterministic spread threshold is used instead of randomness so tests are repeatable.
- The frontend is web-based to avoid prohibited terminal UI libraries.
- No external libraries are required; `make deps` is intentionally a no-op.
