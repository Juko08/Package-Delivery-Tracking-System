# Package Delivery Tracking System

A simple terminal-based C++ program for adding, processing, tracking, and reporting packages.

## Build and run
From the project folder with a C++17 compiler installed:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o tracking
./tracking
```

On Windows PowerShell, compile with `g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o tracking.exe` and run `./tracking.exe`.

## Features
Add validated packages, process the next package FIFO, search by tracking number, advance status, show waiting/all packages, sort reports by tracking number or weight, and show a summary.

## Data structures
- `vector<Package>` stores all records.
- `queue<string>` stores waiting tracking numbers in FIFO order.
- `unordered_map<string, size_t>` maps unique tracking numbers to vector indexes for fast lookup.

## Limits
Packages only exist while the program is running; there is no file saving. The status-update option advances to the next allowed status automatically. Blank spaces alone are not treated as empty fields.

## Documentation
See `docs/design.md`, `docs/pseudocode.md`, `docs/analysis.md`, and `docs/test-plan.md`.
