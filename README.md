# Airport Route Explorer - Week 1

Token: A01
Origin airport: LAX



## Overview

This C++17 program reads flight information from a csv file and builds a directed adjecency-list graph.

Each airport stores a list of its outgoing flights. Each flight stores its destination, distance, and cost. Airports that only appear as destinations are included in the graph.

The program displays the total number of airports and flights, then allows the user to request outgoing flights for an airport code.



## Build

Run this command from the project folder:

g++ -std=c++17 -Wall -Wextra main.cpp -o airport_project



## Run

For the small dataset:

./airport_project small_test.csv

For the full dataset:

./airport_project airports.csv

When prompted, enter an airport code such as LAX.
Enter quit to end the program.



## Input Format

The csv header must be:

Origin_airport,Destination_airport,Origin_city,Destination_city,Distance,Cost

City fields including commas must be enclosed in double quotation marks (ie: "Allentown, PA").
Distance and cost must be positive integers.
Blank lines are ignored.

A flight from one airport to another does not automatically create a flight in the reverse direction.



## Testing Completed

- small_test.csv: 10 airports and 15 directed flights.
- ABC: correct outgoing flights to BCD and FGH.
- Unknown airport: displays a message and accepts another request.
- airports.csv: 166 airports and 384 directed flights.
- LAX: displays all six expected outgoing flights.
- FAT: recognized as an airport with no outgoing flights.
- Missing file: displays a clear error message.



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
