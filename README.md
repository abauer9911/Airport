# Airport Route Explorer - Week 1

Token: A01
Origin airport: LAX
Destination airport: ATL



## Overview

This C++17 program reads flight information from a csv file and builds a directed adjecency-list graph.

Each airport stores a list of its outgoing flights. Each flight stores its destination, distance, and cost. Airports that only appear as destinations are included in the graph.

The program supports:
- Displaying airport and flight counts.
- Displaying outgoing flights.
- Breadth-first search (BFS).
- Depth-first search (DFS).
- Finding a route with the fewest flights.
- Ranking airports by their total inbound and outbound flights.



## Build

Run this command from the project folder:

g++ -std=c++17 -Wall -Wextra main.cpp -o airport_project



## Run

For the small dataset:

./airport_project small_test.csv

For the full dataset:

./airport_project airports.csv

Keep the CSV file in the folder where the commands are run, or provide a path to the file.

### Menu

Users chooses between the following options:
1. Show outgoing flights
2. Breadth-first search
3. Depth-first search
4. Find route with fewest flights
5. Rank airport connections
6. Show airport and flight counts
0. Quit


Enter airport codes in uppercase, such as LAX or ATL.
At the main menu, either 0 or quit ends the program.

Unknown airport codes and invalid menu options display a message without terminating the program (and takes the user back to the menu).




## Input Format

The csv header must be:

Origin_airport,Destination_airport,Origin_city,Destination_city,Distance,Cost

City fields including commas must be enclosed in double quotation marks (ie: "Allentown, PA").
Distance and cost must be positive integers.
Blank lines are ignored.

A flight from one airport to another does not automatically create a flight in the reverse direction.


## Queue and BFS

BFS uses a custom FIFO queue backed by a vector of airport indicies.

The queue tracks its front position instead of shifting all elements when removing an item. Dequeuing an empty queue returns -1.

BFS marks airports when they are enqueued adn records them in dequeue order. Outgoing neighbors are processed in ascending airport code order.

Each airport's parent records which airport first discovered it. 
A parent value of -1 means no parent. The source and unreachable airports have this value.


## Fewest-Flight Routes

The route function uses BFS parent links to work backward from the destination, then reverses the collected indicies.

The number of flights is the number of airports in the route minus one.

- An unreachable destination displays NO ROUTE.
- A route from an airport to itself contains that airport and zero flights.
- Invalid airport codes display an unknown-airport message.

### Assigned Query:

LAX -> EWR -> ATL
Flights: 2


## DFS

DFS uses recursion and records airports in first visit order.

Outgoing neighbors are processed in ascending airport code order.
Airports are marked before exploring their neighbors, preventing
repeated visits and endless cycles.

BFS and DFS create fresh search state for every query.
Both search orders include the starting airport.


## Connection Ranking

Each flight adds:
- One outbound count at its origin.
- One inbound count at its destination.

Airports are ranked by inbound plus outbound flights, highest first.
Equal totals are ordered by airport code ascending.

The program uses a manually implemented insertion sort for the
connection ranking and for alphabetical neighbor ordering.

Airports with zero inbound or zero outbound flights remain included.
Counts are based on flight rows, not distinct neighboring airports.


## Testing Completed

Completed tests covered:
- Loading both supplied CSV files.
- Directed graph construction and stored flight values.
- Airport and flight counts.
- Outgoing-flight displays.
- Destination-only airports.
- Unknown airports and continued program operation.
- FIFO queue order, empty removal, and queue reuse.
- Alphabetical neighbor ordering.
- BFS dequeue order and parent links.
- DFS recursive first-visit order.
- Repeated searches with fresh state.
- Fewest-flight routes.
- Unreachable destinations and same-airport routes.
- Inbound and outbound flight counts.
- Connection ranking and alphabetical tie-breaking.
- Menu operation and normal exit.


Expected dataset counts:
- small_test.csv: 10 airports and 15 directed flights.
- airports.csv: 166 airports and 384 directed flights.

See tests.md for test details and results.



## Testing Still To Complete

- Blank lines.
- Malformed rows and quotation marks.
- Missing fields.
- Invalid, zero, negative, and out of range numeric values.



## Known Issues and Limitations

No observed problems occured during testing so far. Malformed input and blank line test still pending.

Airport lookup is case-sensitive; codes must be entered as they appear in the dataset (ie: LAX not lax).

The header must match the specified column names and order exactly.
Escaped quotation marks adn embedded newlines not supported.

The custon queue keeps removed entries in its vector until the queue is destroyed. BFS creates a new queue for each search
