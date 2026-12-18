# RoboWarehouse — Robot Task Manager (CET211 · Project 05 · Team T22)

A C++17 warehouse robot task simulator built for **CET211 — Data Structures and Algorithms (Fall 2026, Team T22)** using structs, functions, and manually implemented data structures (zero STL containers), accompanied by a clean interactive web dashboard.

## Data Structures Implemented (No STL Containers)

1. **Linked FIFO Task Queue (`TaskQueue`)** — Singly linked queue (`front`, `rear`, `count`, capacity guard, and full dynamic memory cleanup on exit) managing pending `PICK` and `RESTOCK` tasks.
2. **Fixed Three-Element Inventory Array (`int inventory[3]`)** — Tracks live stock counts for `Product A`, `Product B`, and `Product C`, preventing negative stock on oversized `PICK` requests.
3. **Fixed Five-Record Array Result Log (`ResultLog`)** — Retains the last 5 executed task outcomes (`SUCCESS` or `FAILED`).
4. **Bonus Successful Task IDs Stack (`SuccessStack`)** — Fixed-capacity array LIFO stack recording successful task IDs without stock rollback.

## Project Layout

- `DataStructures.h` / `DataStructures.cpp` — Manual Queue, Result Log, and Bonus Stack implementations
- `Warehouse.h` / `Warehouse.cpp` — Core warehouse operations (`addTask`, `executeNext`, `showPending`, `showStock`, `showRecent`, `findTask`, `showSuccessStack`, `showDashboard`)
- `InputUtils.h` / `InputUtils.cpp` — Safe line-based input validation and overflow protection
- `main.cpp` — Interactive numbered console menu (`0`–`8`)
- `tests/test_robowarehouse.cpp` — Automated functional and edge-case verification suite
- `dashboard/` — Standalone offline web dashboard (`index.html`, `styles.css`, `app.js`)

## Build & Run (C++17 Console App)

```bash
make
./robowarehouse
```

Or compile directly with `g++`:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp DataStructures.cpp Warehouse.cpp InputUtils.cpp -o robowarehouse
./robowarehouse
```

## Run Automated Tests

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic tests/test_robowarehouse.cpp DataStructures.cpp Warehouse.cpp InputUtils.cpp -o tests/test_robowarehouse
./tests/test_robowarehouse
```

## Web Dashboard

Open `dashboard/index.html` directly in any browser to use the interactive visual dashboard offline.
