const gridElement = document.getElementById("grid");
const stepCounter = document.getElementById("stepCounter");
const statusText = document.getElementById("statusText");

let width = 8;
let height = 6;
let grid = [];
let step = 0;

function emptyGrid() {
    grid = [];
    for (let y = 0; y < height; y++) {
        grid[y] = [];
        for (let x = 0; x < width; x++) {
            grid[y][x] = { fuel: "grassland", state: "unburned", elevation: 100 };
        }
    }
}

function applyBackendState(state) {
    width = state.width;
    height = state.height;
    emptyGrid();

    for (const cell of state.cells) {
        if (cell.y >= 0 && cell.y < height && cell.x >= 0 && cell.x < width) {
            grid[cell.y][cell.x] = {
                fuel: cell.fuel,
                state: cell.state,
                elevation: cell.elevation
            };
        }
    }
}

async function loadBackendState() {
    try {
        const response = await fetch("state.json", { cache: "no-store" });
        if (!response.ok) {
            throw new Error("state.json not found");
        }

        const state = await response.json();
        applyBackendState(state);
        statusText.textContent = `Loaded backend state. Wind: ${state.wind.direction} ${state.wind.speed} km/h`;
    } catch (error) {
        initializeFallbackSimulation();
        statusText.textContent = "Using browser fallback state. Run ./wildfire_sim to generate frontend/state.json.";
    }

    createGrid();
}

function createGrid() {
    gridElement.innerHTML = "";
    gridElement.style.gridTemplateColumns = `repeat(${width}, 40px)`;

    for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
            const cell = document.createElement("div");
            cell.classList.add("cell");
            cell.title = `(${x}, ${y}) ${grid[y][x].fuel}, ${grid[y][x].state}, elevation ${grid[y][x].elevation}`;

            if (grid[y][x].state === "burning") {
                cell.classList.add("burning");
                cell.textContent = "🔥";
            } else if (grid[y][x].state === "burned_out") {
                cell.classList.add("burned");
            } else if (grid[y][x].state === "firebreak") {
                cell.classList.add("firebreak");
                cell.textContent = "—";
            } else if (grid[y][x].fuel === "rock") {
                cell.classList.add("rock");
            } else if (grid[y][x].fuel === "forest") {
                cell.classList.add("forest");
            } else {
                cell.classList.add("normal");
            }

            gridElement.appendChild(cell);
        }
    }
}

function initializeFallbackSimulation() {
    width = 8;
    height = 6;
    step = 0;
    stepCounter.textContent = "Step: 0";
    emptyGrid();

    grid[2][3] = { fuel: "forest", state: "burning", elevation: 125 };
    grid[2][5] = { fuel: "grassland", state: "firebreak", elevation: 145 };
    grid[3][2] = { fuel: "rock", state: "unburned", elevation: 150 };
    grid[1][4] = { fuel: "forest", state: "unburned", elevation: 140 };
}

function hasActiveFire() {
    for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
            if (grid[y][x].state === "burning") {
                return true;
            }
        }
    }
    return false;
}

function canBurn(cell) {
    return cell.fuel !== "rock" &&
           cell.state !== "burning" &&
           cell.state !== "burned_out" &&
           cell.state !== "firebreak";
}

function spreadFire() {
    if (!hasActiveFire()) {
        return;
    }

    const nextGrid = JSON.parse(JSON.stringify(grid));

    for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
            if (grid[y][x].state === "burning") {
                const directions = [
                    [1, 0], [-1, 0], [0, 1], [0, -1]
                ];

                for (const [dx, dy] of directions) {
                    const nx = x + dx;
                    const ny = y + dy;
                    if (nx >= 0 && nx < width && ny >= 0 && ny < height && canBurn(grid[ny][nx])) {
                        nextGrid[ny][nx].state = "burning";
                    }
                }

                nextGrid[y][x].state = "burned_out";
            }
        }
    }

    grid = nextGrid;
    step++;
    stepCounter.textContent = "Step: " + step;
    createGrid();
}

function suppressFire() {
    for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
            if (grid[y][x].state === "burning") {
                grid[y][x].state = "unburned";
                createGrid();
                return;
            }
        }
    }
}

function startFire() {
    if (!hasActiveFire()) {
        grid[2][3].state = "burning";
        createGrid();
    }
}

function resetSimulation() {
    step = 0;
    stepCounter.textContent = "Step: 0";
    loadBackendState();
}

loadBackendState();
