# Delivery Dispatch Engine (C++17)

A small, standalone, testable C++ dispatch simulation for assigning delivery orders to drivers.

## Features
- Drivers with positions and maximum simultaneous order capacity.
- Orders with pickup/drop-off coordinates and priority.
- Priority-first greedy assignment to the nearest *available* driver.
- Deterministic tie-breaking by driver ID and order ID.
- Basic input validation (duplicate IDs, invalid capacities, previously assigned orders).
- CMake build, automated C++ tests, GitHub Actions CI.

## Build and run
Requires a C++17 compiler and CMake 3.16+.

```bash
cmake -S . -B build
cmake --build build
./build/dispatch_demo
ctest --test-dir build --output-on-failure
```

On Windows with Visual Studio, open this folder as a CMake project, build, and run `dispatch_demo.exe` from the generated build output. Alternatively use a Developer PowerShell and the CMake commands above (executable location varies by generator/configuration).

## How the algorithm works
Orders are sorted by descending priority, then ascending order ID. For each order, scan all drivers with spare capacity and choose the closest to the pickup coordinate. Assign and update driver capacity. Unassigned orders remain pending. For D drivers and O orders, runtime is O(O log O + O*D); extra space O(O + D) for indexing/validation (not counting input).

## Limitations / next steps
- Coordinates are **synthetic Euclidean coordinates**, not GPS/road routing. No ETA or real-time traffic.
- Greedy assignments are **not globally optimal**; no route optimization or rebalancing.
- In-memory simulation only: no database, UI, authentication, or live service.
- To extend: add JSON/CSV persistence, dispatch events, unit tests for ties, and compare greedy vs min-cost matching.

## CV description (use only after understanding and verifying your contribution)
"Built a C++17 delivery dispatch simulator with priority-based greedy driver assignment, capacity constraints, automated tests, and CI using CMake/GitHub Actions."

**Note:** This is an AI-generated starter project. Review and understand it, and accurately describe your own contribution before presenting it as personal work.
