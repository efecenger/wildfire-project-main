# Wildfire Spread & Firefighting Resource Deployment Simulation

CSE 211 Data Structures Term Project — **PROJ-09**

# Group Information

- Member 1: Sude Sahbaz
- Member 2: Efe Cenger

# Project Description

This project simulates wildfire spread on a terrain map. Each terrain cell has a fuel type, elevation, and burn state. The fire spreads step by step according to fuel type, wind direction, wind speed, and slope. Firefighting crews can suppress active fires or create firebreaks.

The project includes a C++17 backend, custom pointer-based data structures, test cases, input data files, UML diagrams, and a web-based frontend visualization.

# Main Features

- Pointer-based terrain graph
- BFS-style wildfire frontier processing
- Wind-aware spread scoring
- Elevation/slope effect
- Rock cells and firebreaks that block fire
- Firefighter suppression operation
- Backend-generated `frontend/state.json`
- Web visualization using HTML/CSS/JavaScript

# Data Structures Used

# 1. `TerrainGraph` — Graph Category

The terrain is represented as a graph. Every cell is stored as a `CellNode` , and adjacent cells are connected through pointer-based `NeighborNode` linked lists. This avoids using array/vector-based primary storage for the terrain.

# 2. `Queue<T>` — Linear Category

The fire simulator uses a custom linked queue to process currently burning cells in BFS-style time steps.

# 3. `LinkedList<T>` — Additional Linear Structure

A custom linked list is included for simple sequential storage and unit testing.

No STL containers such as `std::vector`, `std::map`, `std::queue`, or `std::stack` are used as primary storage in the C++ core.

# Project Structure

```text
include/
  core/
  data_structures/
  utils/
src/
  core/
  data_structures/
  utils/
tests/
  test_main.cpp
data/
  input_sample.json
frontend/
  index.html
  style.css
  script.js
docs/
  design_document.md
  uml/
    class_diagram.puml
    sequence_main_flow.puml
Makefile
Doxyfile
.clang-format
README.md
```

# Build Instructions

Install dependencies:

```bash
make deps
```

Build:

```bash
make
```

Run tests:

```bash
make test
```

Run the backend simulation:

```bash
make run
```

Clean build outputs:

```bash
make clean
```

Generate documentation:

```bash
make docs
```

# Usage Example

Default run:

```bash
make run
```

Run with a specific input file:

```bash
./wildfire_sim data/input_sample.json
```

The backend prints the terrain state to the terminal and writes:

```text
frontend/state.json
```

To view the frontend, open `frontend/index.html` in a browser. For best results with `fetch("state.json")`, serve the frontend folder locally:

```bash
cd frontend
python3 -m http.server 8000
```

Then open:

```text
http://localhost:8000
```

# Input Data

The project reads input from `data/input_sample.json`. The file includes:

- terrain width and height
- terrain cells with fuel type and elevation
- fire origin
- wind direction and speed
- protected assets
- firefighting resources

# Tests

`make test` compiles and runs `tests/test_main.cpp`. Current tests cover:

- custom queue enqueue/dequeue
- custom linked list storage
- rock and firebreak blocking
- graph neighbor construction
- wind-aided fire spread
- firefighter suppression

# Known Limitations

- The JSON parser is intentionally lightweight and supports the project input format rather than full JSON grammar.
- Terrain lookup in `TerrainGraph` is linear because cells are pointer-linked instead of array-indexed.
- The frontend loads the final backend state; its buttons provide an additional browser-side demo rather than calling a live C++ API.
