# Development Notes

## 11/3/2026

Change: completed the csv loading function, connecting row parsing and flight insertion to build graph from a file.

Test: Ran both supplied datasets and confirmed 10 airports and 15 flights for small_test.csv, adn 166 airports and 384 flights for airports.csv. Also checked LAX, a destination only airport (FAT), an unknown airport, and a missing file.

## 11/15/2026

Change: Added a vector-backed FIFO queue with a front index.
Added an insertion-sort helper to process outgoing neighbors
in ascending airport-code order.

Test: Confirmed FIFO removal order, safe removal from an empty
queue, and reuse after the queue became empty. Added neighbors
in an unordered sequence and confirmed they were returned as
BCD, DEF, FGH.

## 11/17/2026

### BFS and Routes

Change: Added BFS with visited flags and parent links. Added route
reconstruction to return a route with the fewest flights.

Test: Confirmed the BFS order and parent links from ABC in
small_test.csv. ABC to KLM returned ABC -> FGH -> HJK -> KLM
with three flights. ABC to EFG returned NO ROUTE, and ABC to ABC
returned one airport with zero flights. Invalid airports did not
prevent later valid queries.

### DFS

Change: Added recursive DFS using alphabetical neighbor ordering
and fresh visited information for each search.

Test: Confirmed the first-visit order from ABC:
ABC BCD DEF GHJ CDE JKL KLM HJK FGH.
Repeated searches returned the same order, and a valid search
still worked after an invalid-source test.

### Connection Counts and Ranking

Change: Added inbound and outbound flight counts for every airport.
Used insertion sort to rank by total connections descending,
with airport code ascending for ties.

Test: Confirmed inbound and outbound sums of 15 each for small_test.csv
and 384 each for airports.csv. Checked the small dataset's ranking.
In the full dataset, CLE, CLT, and LAX each had six total connections
and appeared in the correct alphabetical relative order.

### Menu and Assigned Query

Change: Connected outgoing flights, BFS, DFS, routes, rankings,
and counts to a repeating menu.

Test: Checked the menu options, invalid input, and normal exit.
The assigned query LAX to ATL returned LAX -> EWR -> ATL with
two flights. BFS and DFS from LAX each reached 32 airports,
including LAX. Compared their orders with the trace. 


## 12/4/2026
### Binary Min-Heap

Change: Added a vector-backed binary min-heap with insertion,
minimum removal, and an empty check. Entries are ordered by
distance, then airport code.

Test: Confirmed removal order, alphabetical ties, duplicate airport
entries, reuse after becoming empty, and safe handling of an
empty removal.

## 12/5/2026
### Dijkstra and Menu Integration

Change: Added Dijkstra's algorithm, least-distance route display,
and menu option 7. Added alphabetical flight ordering and checks
for outdated heap entries.

Test: CDE to KLM returned CDE -> DEF -> GHJ -> HJK -> KLM,
distance 16, and 4 flights. Also confirmed unreachable and
same-airport results, repeated searches, and a valid query after
an invalid airport in the same run.