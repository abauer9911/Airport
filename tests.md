# Airport Route Explorer Tests

Token: A01
Assigned origin: LAX

## Build

Command:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o airport_project
```

Result: The program compiled successfully.

## Test 1 — Graph Construction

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

## Test 2 — Load the Small Dataset

Command:

```bash
./airport_project small_test.csv
```

Expected:
- Airports: 10
- Flights: 15

Actual: The program displayed 10 airports and 15 flights.

## Test 3 — Display ABC Flights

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

## Test 4 — Load the Full Dataset

Command:

```bash
./airport_project airports.csv
```

Expected:
- Airports: 166
- Flights: 384

Actual: The program displayed 166 airports and 384 flights.

## Test 5 — Display LAX Flights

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

## Test 6 — Destination-Only Airport

While running with airports.csv, entered:

```text
FAT
```

Expected:

```text
No outgoing flights from FAT.
```

Actual: The program recognized FAT and displayed the expected message.

## Test 7 — Unknown Airport

While running with small_test.csv, entered ZZZ, followed by ABC.

Expected:
- Display "Unknown airport: ZZZ".
- Continue accepting input.
- Display ABC's outgoing flights when ABC is entered.

Actual: The program displayed the unknown-airport message and then
successfully displayed ABC's flights.

## Test 8 — Exit

Entered:

```text
quit
```

Expected: The program ends normally.

Actual: The program ended normally.