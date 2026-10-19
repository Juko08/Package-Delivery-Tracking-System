# Progression 4 - Test Plan

I compiled the project with `g++ -std=c++17 -Wall -Wextra -pedantic` and ran the menu using sample input. I also used a temporary C++ test driver to check the linear search, map indexes, queue copy, and sorting. The temporary driver is not part of the submitted project.

| Action / input | Expected result | Actual result | Pass/Fail |
| --- | --- | --- | --- |
| Summary before adding packages | All counts and weights zero; no heaviest | Displayed zero values and None | Pass |
| Add PK1 / Alex / Fresno / 2.5 | PK1 added as Waiting | Added PK1 | Pass |
| Add PK2 / Sam / Merced / 5 and PK3 / Jo / Sacramento / 7 | All packages stored in order | Added both packages | Pass |
| Display waiting twice | Same FIFO order; queue unchanged | Temporary test confirmed the queue contents remained unchanged | Pass |
| Add duplicate PK1 | Reject duplicate | Duplicate was rejected | Pass |
| Enter weight 0 and -1, then 3 | Reject invalid weights and accept 3 | Prompt repeated until positive input | Pass |
| Process next | Oldest waiting package becomes Processed | PK1 processed first | Pass |
| Process all, then process empty queue | Show message instead of crashing | Displayed No waiting packages | Pass |
| Find existing PK2 and missing PK99 | Show PK2; show not found for PK99 | Both responses matched | Pass |
| Compare linear search with hash lookup | Both return the same index for existing packages | Direct test checked PK1 and PK2; missing PK99 returned -1 | Pass |
| Try status update on Waiting PK2 | Reject invalid transition | Displayed invalid status change | Pass |
| Update PK1 twice after processing | Processed -> In Transit -> Delivered | Both transitions worked | Pass |
| Try update on Delivered PK1 | Reject invalid transition | Rejected update | Pass |
| Sorted report by tracking number | Ascending tracking numbers | Sorted correctly | Pass |
| Sorted report by weight | Lightest first | Sorted correctly | Pass |
| Sort copy, then find via hash map | Original collection and map still match | Direct test confirmed original indexes and records unchanged | Pass |
| Summary after four packages | Total 4; weight 17.5; average 4.375, displayed 4.38; heaviest PK3 | Values matched | Pass |
| Blank/whitespace fields and non-finite weights | Reject invalid entries | Validation checks added in code; manually verify in VS Code if demonstrating | Needs manual check |

## Notes
The automated menu run and direct function tests passed. The program stores data only during the current run, so start with an empty program when recording the video. Test it once on your own computer before submission.
