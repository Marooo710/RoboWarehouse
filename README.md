# RoboWarehouse — Robot Task Manager (CET211 · Project 05 · Team T22)

Official **Team T22** implementation and complete submission package for **CET211 — Data Structures and Algorithms (Fall 2026)** at Elsewedy University of Technology (SUTech) — Polytechnic of Egypt.

## Complete Submission Package

- **[`T22_RoboWarehouse.zip`](T22_RoboWarehouse.zip)** — Ready-to-submit ZIP archive containing all 6 required deliverables:
  1. **C++17 Source Files (`.cpp` & `.h`)**: `main.cpp`, `DataStructures.h`, `DataStructures.cpp`, `Warehouse.h`, `Warehouse.cpp`, `InputUtils.h`, `InputUtils.cpp` (zero STL containers)
  2. **[`README.txt`](README.txt)** — Team names & IDs, compilation instructions, menu commands, and sample run
  3. **[`T22_RoboWarehouse_Report.pdf`](T22_RoboWarehouse_Report.pdf)** — 4-page technical report (problem, data structures, main algorithms, architecture diagram, test results, team contributions, and AI-use statement)
  4. **[`screenshots/`](screenshots/)** — Normal case, error/edge cases, final result, and companion visual dashboard screenshots
  5. **[`CONTRIBUTION_LOG.txt`](CONTRIBUTION_LOG.txt)** — 5-member contribution and weekly milestone log
  6. **[`AI_STATEMENT.txt`](AI_STATEMENT.txt)** — Honest AI and outside-help declaration

> **Before uploading to LMS:** Fill in the 5 student IDs and remaining member names in `README.txt`, `CONTRIBUTION_LOG.txt`, and the report if needed.

## Data Structures Implemented (No STL Containers)

1. **Singly Linked FIFO Task Queue (`TaskQueue`)** — Dynamic `TaskNode` pointers (`front`, `rear`, `count`, capacity guard, and full `clearQueue` deallocation on exit).
2. **Fixed Three-Element Inventory Array (`int inventory[3]`)** — Tracks stock for `Product A`, `Product B`, and `Product C`, preventing negative stock on oversized `PICK` tasks.
3. **Fixed Five-Record Array Result Log (`ResultLog`)** — Retains the last 5 executed task outcomes (`SUCCESS` / `FAILED`).
4. **Official Bonus LIFO Stack (`SuccessStack`)** — Fixed-capacity array stack recording successful task IDs without stock rollback.

## Screenshots

| Normal Case | Error & Edge Cases |
| :---: | :---: |
| ![Normal Case](screenshots/01_normal_case.png) | ![Error and Edge Cases](screenshots/02_error_and_edge_cases.png) |

| Final Result & Bonus Stack | Companion Web Dashboard |
| :---: | :---: |
| ![Final Result](screenshots/03_final_result.png) | ![Web Dashboard](screenshots/04_web_dashboard.png) |

## Build & Run

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp DataStructures.cpp Warehouse.cpp InputUtils.cpp -o robowarehouse
./robowarehouse
```
