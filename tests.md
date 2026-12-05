# Airport Route Explorer Tests

Token: A01
Assigned origin: LAX
Assigned destination: ATL

## Build

Command:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o airport_project
```

Result: The program compiled successfully.

## Week 1 Tests

### Test 1 — Graph Construction

Used temporary test code to add these flights to an empty graph:

- ABC to BCD: distance 1, cost 2.
- ABC to FGH: distance 10, cost 12.

Expected:
- 3 distinct airports.
- 2 directed flights.
- ABC has 2 outgoing flights.
- BCD exists but has no outgoing flights.
- Both flights retain their correct destination, distance, and cost.

Actual: The output matched all expected results.

This confirmed that ABC was not added twice and that adding a flight
did not automatically create a return flight.

The temporary test code was removed after testing.

### Test 2 — Load the Small Dataset

Command:

```bash
./airport_project small_test.csv
```

Expected:
- Airports: 10
- Flights: 15

Actual: The program displayed 10 airports and 15 flights.

### Test 3 — Display ABC Flights

While running with small_test.csv, entered:

```text
ABC
```

Expected:

```text
Outgoing flights from ABC:
ABC to BCD, distance 1, cost 2
ABC to FGH, distance 10, cost 12
```

Actual: Both flights were displayed with the correct values.

### Test 4 — Load the Full Dataset

Command:

```bash
./airport_project airports.csv
```

Expected:
- Airports: 166
- Flights: 384

Actual: The program displayed 166 airports and 384 flights.

### Test 5 — Display LAX Flights

While running with airports.csv, entered:

```text
LAX
```

Expected:

```text
Outgoing flights from LAX:
LAX to BOS, distance 2611, cost 345
LAX to EWR, distance 2454, cost 81
LAX to FAT, distance 209, cost 314
LAX to OMA, distance 1330, cost 249
LAX to TOL, distance 1952, cost 84
LAX to YUM, distance 237, cost 78
```

Actual: All six flights were displayed with the correct values.

### Test 6 — Destination-Only Airport

While running with airports.csv, entered:

```text
FAT
```

Expected:

```text
No outgoing flights from FAT.
```

Actual: The program recognized FAT and displayed the expected message.

### Test 7 — Unknown Airport

While running with small_test.csv, entered ZZZ, followed by ABC.

Expected:
- Display "Unknown airport: ZZZ".
- Continue accepting input.
- Display ABC's outgoing flights when ABC is entered.

Actual: The program displayed the unknown-airport message and then
successfully displayed ABC's flights.

### Test 8 — Exit

Entered:

```text
quit
```

Expected: The program ends normally.

Actual: The program ended normally.


## Week 2 Tests

### Test 9 — Custom FIFO Queue

Added and removed airport indices to check FIFO order.
Also tested removal from an empty queue and reuse after it became empty.

Result: Items were removed in the order they were added.
An empty dequeue returned -1, and the queue worked after reuse.

### Test 10 — Alphabetical Neighbor Ordering

Added ABC's neighbors in the order FGH, BCD, DEF.

Result: The sorted neighbor list was BCD, DEF, FGH.

### Test 11 — Breadth-First Search

Ran BFS from ABC using small_test.csv.

Expected and actual dequeue order:

```text
ABC BCD FGH DEF HJK GHJ KLM CDE JKL
```

Result: BFS reached nine airports, recorded the expected parent links,
and returned the same order when repeated with fresh search state.

### Test 12 — Fewest-Flight Routes

Checked these queries using small_test.csv:

| Query | Expected and actual result |
|---|---|
| ABC to KLM | ABC -> FGH -> HJK -> KLM; 3 flights |
| ABC to EFG | NO ROUTE |
| ABC to ABC | ABC; 0 flights |
| ABC to ZZZ | Unknown airport: ZZZ |
| ZZZ to ABC | Unknown airport: ZZZ |
| ABC to BCD after invalid queries | ABC -> BCD; 1 flight |

Result: All queries returned the expected results, and invalid
airports did not prevent later valid queries.

### Test 13 — Depth-First Search

Ran DFS from ABC using small_test.csv.

Expected and actual first-visit order:

```text
ABC BCD DEF GHJ CDE JKL KLM HJK FGH
```

Result: DFS reached nine airports and handled cycles without
repeated visits. Repeated searches returned the same order.
An invalid source was reported, and a valid search still worked afterward.

### Test 14 — Connection Counts

Counted inbound and outbound flights for both datasets.

Result:
- small_test.csv: 15 inbound and 15 outbound flights in total.
- airports.csv: 384 inbound and 384 outbound flights in total.
- Airports with zero inbound or zero outbound flights were included.

### Test 15 — Connection Ranking and Ties

Sorted the counts using insertion sort.

Expected and actual ranking for small_test.csv:

```text
CDE DEF FGH GHJ HJK KLM ABC BCD JKL EFG
```

Result: Higher totals appeared first, and equal totals were
ordered alphabetically.

In airports.csv, CLE, CLT, and LAX each had six total connections.
CLE appeared before CLT, and CLT appeared before LAX.

### Test 16 — Menu Operation

Checked outgoing flights, BFS, DFS, routes, rankings, and counts
through the menu. Also entered an invalid menu option and an
unknown airport code.

Result: Each feature worked through the menu. Invalid input
displayed a message and allowed another choice. Selecting 0
ended the program normally.

### Test 17 — Assigned Query and Full Dataset Searches

Used airports.csv with source LAX and destination ATL.

Expected and actual route:

```text
LAX -> EWR -> ATL
Flights: 2
```

Result: The route used two flights. BFS and DFS from LAX each
reached 32 airports, including LAX, and matched the hand-traced orders.


## Week 3 Tests - Final Section Tests

### Test 18

Dataset or graph: Standalone heap test.

Input or operation:
Inserted FGH at distance 10, BCD at 4, ABC at 10, DEF at 3,
and a second FGH entry at 2. Removed all entries, reused the heap
with KLM at 7, and attempted removal from an empty heap.

Expected:
- Removal order: FGH 2, DEF 3, BCD 4, ABC 10, FGH 10.
- ABC comes before FGH when their distances are both 10.
- Reusing the heap returns KLM at distance 7.
- Empty removal produces an error.

Actual: All results matched the expected behavior.

Status: PASS

## Test 19 — Fewest-Flight and Least-Distance Routes

Dataset: small_test.csv.
Input: CDE to KLM, using menu options 4 and 7.

Expected:
- Fewest-flight route: CDE -> JKL -> KLM, with 2 flights.
  Its distance is 9 + 8 = 17.
- Least-distance route: CDE -> DEF -> GHJ -> HJK -> KLM,
  with total distance 16 and 4 flights.

Actual:
- Option 4 displayed CDE -> JKL -> KLM and 2 flights.
- Option 7 displayed CDE -> DEF -> GHJ -> HJK -> KLM,
  total distance 16, and 4 flights.

Status: PASS

## Test 20 — Unreachable Destination

Dataset: small_test.csv.
Input: Menu option 7, source CDE, destination EFG.

Expected: NO ROUTE.

Actual: The program displayed NO ROUTE and returned to the menu.

Status: PASS

## Test 21 — Same Source and Destination

Dataset: small_test.csv.
Input: Menu option 7, source CDE, destination CDE.

Expected: Route CDE, total distance 0, and 0 flights.

Actual: The program displayed CDE, total distance 0, and 0 flights.

Status: PASS

## Test 22 — Invalid Airport Followed by a Valid Query

Dataset: small_test.csv.
Input: In the same run, used option 7 for ZZZ to KLM,
then used option 7 again for CDE to KLM.

Expected:
- The first query reports Unknown airport: ZZZ.
- The program continues accepting input.
- The second query returns the least-distance route with
  total distance 16 and 4 flights.

Actual: The invalid airport was reported, and the following
valid query returned the expected route, distance, and flight count.

Status: PASS

## Test 23 — Ranking Tie

Dataset: small_test.csv.
Input: Connection ranking from the completed Week 2 ranking test,
available through menu option 5.

Expected: CDE, DEF, FGH, GHJ, and HJK each have 4 total connections.
Their order must be CDE, DEF, FGH, GHJ, HJK.

Actual: The ranking showed all five airports with totals of 4
in the expected alphabetical order.

Status: PASS

## Test 24 — Repeated Dijkstra Searches

Dataset: small_test.csv.
Input: Called Dijkstra twice for CDE to KLM in the temporary test.

Expected: Both searches return a total distance of 16.

Actual: Both searches returned 16, confirming that each search
starts with fresh state.

Status: PASS