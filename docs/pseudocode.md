# Progression 2 - Pseudocode

## Add package and duplicate check
1. Read tracking number.
2. If empty or already in hash map, show error and stop.
3. Read recipient and destination. If either is empty, show error and stop.
4. Read a positive weight (ask again if invalid).
5. Add a new `Waiting` record to the vector.
6. Store tracking number -> new vector index in the hash map.
7. Enqueue the tracking number.

## Process next (dequeue)
1. If queue is empty, show a message and stop.
2. Read tracking number at front and dequeue it.
3. Find its vector index in the hash map.
4. Change its status to `Processed` and display the record.

## Hash lookup
1. Read tracking number.
2. Use `map.find(number)`.
3. If found, display vector record at stored index; otherwise display not found.

## Linear search
1. Loop from the first vector record to the last.
2. Compare each tracking number to the requested one.
3. Return its index on a match, or -1 if no match.

## Status update
1. Look up the tracking number in the hash map.
2. If missing, show error.
3. If `Processed`, change to `In Transit`.
4. Else if `In Transit`, change to `Delivered`.
5. Otherwise reject the transition. `Waiting` can only change through processing.

## Display waiting queue without changing it
1. Copy the queue.
2. While the copy is not empty, look up and display its front record, then dequeue from the copy.
3. Leave the real queue alone.

## Selection sort report
1. Copy the vector.
2. Ask to sort by tracking number or weight.
3. For each position, find the smallest remaining value.
4. Swap it into that position.
5. Display the sorted copy.

## Summary
1. Start all status counts and total weight at zero.
2. Loop through packages, count each status, add weight, and remember the heaviest.
3. Print total packages, each status count, and total weight.
4. If total is zero, print average 0 and no heaviest package; otherwise divide total weight by count and display the heaviest.
