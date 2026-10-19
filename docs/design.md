# Progression 1 - Design

## Overview
This terminal-based C++ program lets a user add packages, process them in order, look them up, update their status, and view reports.

## Package record and storage
Each `Package` has a tracking number, recipient, destination, weight, and status. A `vector<Package>` holds all records. A new package starts with status `Waiting`.

## Queue and hash table
A `queue<string>` holds the tracking numbers of waiting packages. FIFO means the package added first gets processed first, which is fair for the processing line. An `unordered_map<string, size_t>` connects each unique tracking number to its position in the vector. This makes exact lookups fast on average.

## Keeping everything consistent
Before adding a package, the program checks the map for duplicates and checks the required fields. When added, the record goes in the vector, the tracking number goes in the queue, and its index goes in the map. Processing removes the front tracking number from the queue and changes the matching vector record to `Processed`. Later status changes update the same vector record. We never delete or reorder the original vector, so stored indexes stay correct. Sorted reports use a copy.

## Main functions
`addPackage`, `processNext`, `findPackage`, `updateStatus`, `displayWaiting`, `displayAll`, `sortedReport`, and `systemSummary` handle the menu options. `linearSearch` is a separate function used for search comparison. `selectionSort` sorts a copied report. `askNumber`, `askWeight`, `askText`, and `printPackage` handle input and output.

## Search, sort, and program flow
The menu repeats until the user chooses 9. Hash lookup finds a package by its tracking number. Linear search checks each vector element until it finds a match. Selection sort makes a report sorted by tracking number or weight. Sorting a copy protects the original order and map indexes. The vector is good for storing and looping through all records, the queue is good for FIFO work, and the hash table is good for fast exact searches.
