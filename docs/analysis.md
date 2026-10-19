# Progression 2 - Big-O Analysis

Let N be the number of packages.

| Operation | Expected time | Why |
| --- | --- | --- |
| Linear search | O(N) | It may check every package. |
| Hash lookup (`unordered_map`) | O(1) average, O(N) worst | Hashing normally reaches a key quickly, but collisions can make a search slower. |
| Queue `push` / `pop` | O(1) | Adds at the back or removes from the front. |
| Selection sort | O(N²) | It checks the remaining elements for every position. |
| Summary | O(N) | Visits every package once. |

## Sorting details
I implemented **selection sort** for tracking number (alphabetical order) and weight (smallest first). It runs in O(N²) time, even when the list is already sorted, and uses O(1) extra space within the sorting procedure. The report first copies the vector, which takes O(N) additional space. Sorting a copy means the original vector and the indexes stored in the hash map do not change. Sorted reports make it easier to read packages by tracking number or compare package weights.

## Search comparison
The menu uses hash lookup, while `linearSearch` is a separate function for comparison. For a small number of packages, either search works. As the list grows, linear search can need more comparisons, while hash lookup is usually constant time on average. A collision happens when different keys end up in the same hash bucket; many collisions can lead to O(N) worst-case lookup.
