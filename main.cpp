#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <sstream>

struct Flight {
    std::string destination;
    int distance;
    int cost;
};

struct Airport {
    std::string code;
    std::vector<Flight> outgoing;
};

struct Graph {
    std::vector<Airport> airports;
    int flight_count = 0;
};





// Split a row into six fields. A comma inside double quotes is part of a field.
// Reject malformed rows according to this week's instructions.
std::vector<std::string> parse_row(const std::string& row) {
    std::vector<std::string> fields;
    std::string field;

    bool inside_quotes = false;
    bool quote_closed = false;

    // read row one char at a time
    for (char character : row) {
        if (inside_quotes) {
            // quote ends the section
            if (character == '"') {
                inside_quotes = false;
                quote_closed = true;
            }
            else {
                // keep everything else, including comma
                field += character;
            }
        } else if (character == ',') {
            //comma outside quotes ends field
            fields.push_back(field);
            field.clear();
            quote_closed = false;
        } else if (character == '"') {
            // opening quote must be at start of field
            if (!field.empty() || quote_closed) {
                throw std::runtime_error("Quotation mark in invalid position.");
            }

            inside_quotes = true;
        } else {
            // after closing quote -> only comma or row end is valid
            if (quote_closed) {
                throw std::runtime_error("Unexpected character after a cloding quotation mark.");
            }

            field += character;
        }
    }

    // if inside quotes -> must have closing quote
    if (inside_quotes) {
        throw std::runtime_error("Missing closing quotation mark.");
    }

    // last field has no comma after -> add it
    fields.push_back(field);

    if (fields.size() != 6) {
        throw std::runtime_error("Each row must contain six fields.");
    }

    return fields;
}





// Find an airport by code; return its index or -1 when it is absent.
int find_airport(const Graph& graph, const std::string& code) {
    // Check each airport in vector
    for (int i = 0; i < static_cast<int>(graph.airports.size()); i++) {
        // If airport's code code matches requested code -> return it's position in vector
        if (graph.airports[i].code ==code) {
            return i;
        }
    }

    // If all checked without finding match
    return -1;
}




// convert text to pos integer
// reject missing, invalid, or out of range vals
int read_positive_int(const std::string& text) {
    std::istringstream input(text);
    int value;
    char extra;


    // try to read int
    if (!(input >> value)) {
        throw std::runtime_error("Distance and cost must be integers.");
    }

    // check for leftover non whitespace chars
    if (input >> extra) {
        throw std::runtime_error("Distance and cost must be whole integers.");
    }

    // zero and neg vals not allowed
    if (value <= 0) {
        throw std::runtime_error("Distance and cost must be greater than zero.");
    }

    return value;
}




// Add both endpoint vertices if needed, then add ONE directed flight.
void add_flight(Graph& graph, const std::vector<std::string>& fields) {
    // check num of fields before accessing positions
    if (fields.size() != 6) {
        throw std::runtime_error("Each row must contain six fields.");
    }

    // fields must contain something other than whitespace
    for (int i = 0; i < 6; i++) {
        if (fields[i].find_first_not_of(" \t\r\n") == std::string::npos) {
            throw std::runtime_error("A required field is empty.");
        }
    }

    // convert + validate numbers before changing graph
    int distance = read_positive_int(fields[4]);
    int cost = read_positive_int(fields[5]);

    // look for origin airport
    int origin_index = find_airport(graph, fields[0]);

    // if origin missing -> add it
    if (origin_index == -1) {
        Airport origin;
        origin.code = fields[0];
        graph.airports.push_back(origin);

        // newly added airport is at last posit
        origin_index = static_cast<int>(graph.airports.size()) - 1;
    }

    // look for dest after adding origin
    int destination_index = find_airport(graph, fields[1]);

    // add dest (even if no outgoing)
    if (destination_index == -1) {
        Airport destination;
        destination.code = fields[1];
        graph.airports.push_back(destination);
    }

    //create flight
    Flight flight;
    flight.destination = fields[1];
    flight.distance = distance;
    flight.cost = cost;

    //store in origin airport's outgoing list
    graph.airports[origin_index].outgoing.push_back(flight);

    // count flight just added
    graph.flight_count++;
}






// Open the named file, read the header and rows, and build the graph.
// read csv -> return completed graph
Graph load_graph(const std::string& filename) {
    std::ifstream file(filename);

    // make sure file actually opened correctly
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }

    Graph graph;
    std::string line;
    int line_number = 0;
    bool header_found = false;

    const std::string expected_header = 
        "Origin_airport,Destination_airport,Origin_city,Destination_city,Distance,Cost";

    // read line
    while (std::getline(file, line)) {
        line_number++;

        // remove trailing carriage return from line endings
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        //ignore empty lines and lines with only whitespace
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }

        // first nonblank line = column header
        if (!header_found) {
            if (line != expected_header) {
                throw std::runtime_error("Invalid csv header on line " + std::to_string(line_number));
            }

            header_found = true;
            continue;
        }

        // parse and add flight
        // if either step fails -> include line number in error
        try {
            std::vector<std::string> fields = parse_row(line);
            add_flight(graph, fields);
        } catch (const std::exception& error) {
            throw std::runtime_error("Line " + std::to_string(line_number) + ": " + error.what());
        }
    }

    // check for reading error
    if (file.bad()) {
        throw std::runtime_error("Error reading file: " + filename);
    }

    // empty file / file with only blank lines -> has no header
    if (!header_found) {
        throw std::runtime_error("The file has no csv header.");
    }

    return graph;
}





// Display destination, distance and cost for every outgoing flight.
// Report an unknown code without ending the program.
void show_outgoing(const Graph& graph, const std::string& code) {
    // find requested airport
    int index = find_airport(graph, code);

    // if airport doesm't exist, report and leave
    if (index == -1) {
        std::cout << "Unknown airport: " << code << '\n';
        return;
    }

    // airport exists -> see if it has outgoing
    if (graph.airports[index].outgoing.empty()) {
        std::cout << "No outgoing flights from " << code << ".\n";
        return;
    }

    // display outgoing flights
    std::cout << "Outgoing flights from " << code << ":\n";

    for (const Flight& flight : graph.airports[index].outgoing) {
        std::cout << code << " to " << flight.destination 
            << ", distance " << flight.distance 
            << ", cost " << flight.cost << '\n';
    }
}






int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: airport_project <data.csv>\n";
        return 1;
    }
    try {
        Graph graph = load_graph(argv[1]);
        std::cout << "Airports: " << graph.airports.size() << '\n';
        std::cout << "Flights: " << graph.flight_count << '\n';
        std::string code;
        while (std::cout << "Airport code (or quit): " && std::cin >> code) {
            if (code == "quit") break;
            show_outgoing(graph, code);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}