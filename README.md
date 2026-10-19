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

## References
- Course assignment: Package Delivery Tracking System (CISC 211, 2026).
- Course lectures: [Arrays](https://d-khan.github.io/cisc-courses/data-structures/lectures/arrays/), [Searching and Big-O](https://d-khan.github.io/cisc-courses/data-structures/lectures/searching_and_big_O_notation/), [Sorting](https://d-khan.github.io/cisc-courses/data-structures/lectures/sorting-algorithms/), [Hash Tables](https://d-khan.github.io/cisc-courses/data-structures/lectures/hash-tables/), [Queues](https://d-khan.github.io/cisc-courses/data-structures/lectures/queues/).
- [cppreference C++ containers](https://en.cppreference.com/w/cpp/container).

Only keep references you actually consulted when preparing your submission.
