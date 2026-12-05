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


// Suggested result: indices in dequeue order, plus one parent per vertex.
struct BfsResult {
    std::vector<int> order;
    std::vector<int> parent;
};


struct AirportCount {
    std::string code;
    int inbound = 0;
    int outbound = 0;
};


// entry waiting to be done by Dijkstra
struct HeapEntry {
    int airport_index;
    std::string code;
    long long distance;
};


//store best distances and parent links
struct DijkstraResult {
    std::vector<long long> distance;
    std::vector<int> parent;
};


// return true when 'a' should come before 'b' in heap
bool heap_before(const HeapEntry& a, const HeapEntry& b) {
    if (a.distance != b.distance) {
        return a.distance < b.distance;
    }

    // for equal dist. use alphabetical code order
    return a.code < b.code;
}

class AirportMinHeap {
public:
    bool empty() const {
        return entries.empty();
    }

    // add entry and move upwards as needed
    void insert(const HeapEntry& entry) {
        entries.push_back(entry);

        int index = static_cast<int>(entries.size()) - 1;

        while (index > 0) {
            int parent = (index - 1) / 2;

            //stop if entry already belongs to parent
            if (!heap_before(entries[index], entries[parent])) {
                break;
            }

            //swap entry with parent
            HeapEntry temp = entries[parent];
            entries[parent] = entries[index];
            entries[index] = temp;

            index = parent;
        }
    }

    //remove and return smallest
    HeapEntry remove_min() {
        if (empty()) {
            throw std::runtime_error("Cannot remove from an empty heap.");
        }

        //save root so can return to it
        HeapEntry minimum = entries[0];

        //move last entry to root, remove last position
        entries[0] = entries.back();
        entries.pop_back();

        int index = 0;
        int heap_size = static_cast<int>(entries.size());

        //move replacement root down as needed
        while (index < heap_size) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int smallest = index;

            //compare with left child if exists
            if (left < heap_size && heap_before(entries[left], entries[smallest])) {
                smallest = left;
            }

            //compare with right child if exists
            if (right < heap_size && heap_before(entries[right], entries[smallest])) {
                smallest = right;
            }

            //stop if current entry already belongs there
            if (smallest == index) {
                break;
            }

            //swap with child that should come first
            HeapEntry temp = entries[index];
            entries[index] = entries[smallest];
            entries[smallest] = temp;

            index = smallest;
        }

        return minimum;
    }

private:
    std::vector<HeapEntry> entries;
};


// FIFO queue
class AirportQueue {
public:
    // add index to back of queue
    void enqueue(int airport_index) {
        entries.push_back(airport_index);
    }

    // remove front index
    // return -1 if q is empty
    int dequeue() {
        if (empty()) {
            return -1;
        }

        int airport_index = entries[front_index];
        front_index++;

        return airport_index;
    }

    //return true if no items waiting
    bool empty() const {
        return front_index == entries.size();
    }


private:
    std::vector<int> entries;
    std::size_t front_index = 0;      // avoid shifting on each dequeue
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




// return outgoing neighbor indices in order (ascending by code)
std::vector<int> sorted_neighbors(const Graph& graph, int airport_index) {
    std::vector<int> neighbors;

    // find index for each outgoing flight's destination
    for (const Flight& flight : graph.airports[airport_index].outgoing) {
        int destination_index = find_airport(graph, flight.destination);
        neighbors.push_back(destination_index);
    }

    // insertion sort to order by code
    for (int i = 1; i < static_cast<int>(neighbors.size()); i++) {
        int current = neighbors[i];
        int j = i - 1;

        // move larger codes to the right by one
        while (j >= 0 && graph.airports[neighbors[j]].code > graph.airports[current].code) {
            neighbors[j + 1] = neighbors[j];
            j--;
        }

        //insert current airport into correct position
        neighbors[j + 1] = current;
    }

    return neighbors;
}




//return positions in airport's outgoing list
//sorted by dest. code
std::vector<int> sorted_flight_indices(const Graph& graph, int airport_index) {
    const std::vector<Flight>& flights = graph.airports[airport_index].outgoing;

    std::vector<int> indices;

    //include every outgoing flight
    for (int i = 0; i < static_cast<int>(flights.size()); i++) {
        indices.push_back(i);
    }

    //insertion sort by dest. code
    for (int i = 1; i < static_cast<int>(indices.size()); i++) {
        int current = indices[i];
        int j = i - 1;

        while (j >= 0 && flights[indices[j]].destination > flights[current].destination) {
            indices[j + 1] = indices[j];
            j--;
        }

        indices[j + 1] = current;
    }

    return indices;
}




//find least distance from source to dest
//stop when dest is removed as current min
DijkstraResult dijkstra(const Graph& graph, int source_index, int destination_index) {
    DijkstraResult result;
    int airport_count = static_cast<int>(graph.airports.size());

    //search begins with new distances and parents
    result.distance.resize(airport_count, -1);
    result.parent.resize(airport_count, -1);

    //check both indices before accessing them
    if (source_index < 0 || source_index >= airport_count || destination_index < 0 || destination_index >= airport_count) {
        std::cout << "Invalid Airport.\n";
        return result;
    }

    AirportMinHeap heap;

    //reaching source is zero dist
    result.distance[source_index] = 0;

    heap.insert({
        source_index, 
        graph.airports[source_index].code, 
        0
    });

    while (!heap.empty()) {
        HeapEntry entry = heap.remove_min();
        int current = entry.airport_index;

        //skip old entry if shorter distance found later
        if (entry.distance != result.distance[current]) {
            continue;
        }

        // shortest dist is settled, don't go further
        if (current == destination_index) {
            break;
        }

        std::vector<int> flight_indices = sorted_flight_indices(graph, current);

        for (int flight_index : flight_indices) {
            const Flight& flight = graph.airports[current].outgoing[flight_index];

            int neighbor = find_airport(graph, flight.destination);

            long long possible = result.distance[current] + flight.distance;

            //update only for a first route or shorter route
            if (result.distance[neighbor] == -1 || possible < result.distance[neighbor]) {
                result.distance[neighbor] = possible;
                result.parent[neighbor] = current;

                heap.insert({
                    neighbor, 
                    graph.airports[neighbor].code, 
                    possible
                });
            }
        }

    }

    return result;
}





// visit airports that can be reached in BFS dequeue order
// record airport that 1st discovered each neighbor
BfsResult breadth_first(const Graph& graph, int source_index) {
    BfsResult result;

    // first airport has no parent
    result.parent.resize(graph.airports.size(), -1);

    // handle invalid source index
    if (source_index < 0 || source_index >= static_cast<int>(graph.airports.size())) {
        std::cout << "Invalid starting airport.\n";
        return result;
    }

    //each search starts with fresh visited info
    std::vector<bool> visited(graph.airports.size(), false);
    AirportQueue queue;

    // discover starting airport and put in queue
    visited[source_index] = true;
    queue.enqueue(source_index);

    // continue until no more waiting airports
    while (!queue.empty()) {
        int current = queue.dequeue();

        //record airport when dequeued
        result.order.push_back(current);

        //ongoing neighbors in alphebetical order
        std::vector<int> neighbors = sorted_neighbors(graph, current);

        for (int neighbor : neighbors) {
            if (!visited[neighbor]) {
                // mark neighbor when enqueued
                visited[neighbor] = true;

                //remember which airport discovered it
                result.parent[neighbor] = current;

                queue.enqueue(neighbor);
            }
        }
    }

    return result;
}



std::vector<int> fewest_flight_route(const Graph& graph, int source_index, int destination_index) {
    std::vector<int> route;
    int airport_count = static_cast<int>(graph.airports.size());

    //check both indices before accessing graph
    if (source_index < 0 || source_index >= airport_count ||
        destination_index < 0 || destination_index >= airport_count) {
            
            std::cout << "Invalid airport.\n";
            return route;
        }

        // route to same airport contains just that airport
        if (source_index == destination_index) {
            route.push_back(source_index);
            return route;
        }

        // run BFS to get parent links from source
        BfsResult result = breadth_first(graph, source_index);

        // different airport with no parent was not reached
        if (result.parent[destination_index] == -1) {
            return route;
        }

        //follow parents backwards from dest. to source
        std::vector<int> backward;
        int current = destination_index;

        while (current != -1) {
            backward.push_back(current);
            current = result.parent[current];
        }

        // copy airports into forward order
        for (int i = static_cast<int>(backward.size()) - 1; i >= 0; i--) {
            route.push_back(backward[i]);
        }

        return route;
}


// look up the required airports and display the fewest-flight route
void show_route(
    const Graph& graph,
    const std::string& source_code,
    const std::string& destination_code) {
        
    int source_index = find_airport(graph, source_code);
    int destination_index = find_airport(graph, destination_code);

    //invalid codes should not end program
    if  (source_index == -1) {
        std::cout << "Unknown airport: " << source_code << '\n';
        return;
    }

    if (destination_index == -1) {
        std::cout << "Unknown airport: " << destination_code << '\n';
        return;
    }

    std::vector<int> route = fewest_flight_route(graph, source_index, destination_index);

    if (route.empty()) {
        std::cout << "NO ROUTE\n";
        return;
    }

    std::cout << "Route: ";

    for (int i = 0; i < static_cast<int>(route.size()); i++) {
        if (i > 0) {
            std::cout << " -> ";
        }

        std::cout << graph.airports[route[i]].code;
    }

    std::cout << '\n';

    int flight_count = static_cast<int>(route.size()) - 1;
    std::cout << "Flights: " << flight_count << '\n';
}



void dfs_visit(
    const Graph& graph,
    int current,
    std::vector<bool>& visited,
    std::vector<int>& order) {
    
    // record airport when it is first visited
    visited[current] = true;
    order.push_back(current);

    // process outgoing neighbors in alph. order
    std::vector<int> neighbors = sorted_neighbors(graph, current);

    for (int neighbor : neighbors) {
        if (!visited[neighbor]) {
            dfs_visit(graph, neighbor, visited, order);
        }
    }
}

// return reachable airports in recurssive first-visit order
std::vector<int> depth_first(const Graph& graph, int source_index) {
    std::vector<int> order;

    // report invalid source without ending
    if (source_index < 0 ||
        source_index >= static_cast<int>(graph.airports.size())) {

        std::cout << "Invalid starting airport.\n";
        return order;
    }

    // search starts with all unvisited
    std::vector<bool> visited(graph.airports.size(), false);

    // begin recursive search at source
    dfs_visit(graph, source_index, visited, order);

    return order;
}



std::vector<AirportCount> count_connections(const Graph& graph) {
    std::vector<AirportCount> counts;

    // one count record for every airport
    //keep records in same order as graph.airports
    for (const Airport& airport : graph.airports) {
        AirportCount record;
        record.code = airport.code;
        counts.push_back(record);
    }

    //visit every airport and each of its outgoing flights
    for (int i = 0; i < static_cast<int>(graph.airports.size()); i++) {

        for (const Flight& flight : graph.airports[i].outgoing) {
            int destination_index =
                find_airport(graph, flight.destination);

            // flight leaves airport i
            counts[i].outbound++;

            // arrives at destination
            counts[destination_index].inbound++;
        }
    }

    return counts;
}


// rank using insertion sort
//sort by total connections (descend), then code (ascend)
void sort_connection_counts(std::vector<AirportCount>& counts) {
    for (int i = 1; i < static_cast<int>(counts.size()); i++) {
        AirportCount current = counts[i];
        int current_total = current.inbound + current.outbound;

        int j = i - 1;

        //find where current record goes
        while (j >= 0) {
            int previous_total =
                counts[j].inbound + counts[j].outbound;

            bool should_move =
                previous_total < current_total ||
                (previous_total == current_total &&
                 counts[j].code > current.code);

            if (!should_move) {
                break;
            }

            //move record one position right
            counts[j + 1] = counts[j];
            j--;
        }

        //put saved record into open position
        counts[j + 1] = current;
    }
}




// count, sort, display connections
void show_connection_ranking(const Graph& graph) {
    std::vector<AirportCount> counts = count_connections(graph); //count

    sort_connection_counts(counts); //sort

    std::cout << "Connection ranking (insertion sort)\n";
    std::cout << "Rank Code Inbound Outbound Total\n";

    //display
    for (int i = 0; i < static_cast<int>(counts.size()); i++) {
        int total = counts[i].inbound + counts[i].outbound;

        std::cout << i + 1 << ' '
                  << counts[i].code << ' '
                  << counts[i].inbound << ' '
                  << counts[i].outbound << ' '
                  << total << '\n';
    }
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



//Display the route with lowest total dist
void show_least_distance_route(const Graph& graph, const std::string& source_code, const std::string& destination_code) {
    int source_index = find_airport(graph, source_code);
    int destination_index = find_airport(graph, destination_code);

    //report unknown codes without ending
    if (source_index == -1) {
        std::cout << "Unknown airport: " << source_code << std::endl;
        return;
    }

    if (destination_index == -1) {
        std::cout << "Unknown airport: " << destination_code << std::endl;
        return;
    }


    DijkstraResult result = dijkstra(graph, source_index, destination_index);

    //distance of -1 means destination not reached
    if (result.distance[destination_index] == -1) {
        std::cout << "NO ROUTE\n";
        return;
    }

    //follow parent links backwards from dest to source
    std::vector<int> backward;
    int current = destination_index;

    while (current != -1) {
        backward.push_back(current);
        current = result.parent[current];
    }

    //reverse indices into source to dest order
    std::vector<int> route;

    for (int i = static_cast<int>(backward.size()) - 1; i >= 0; i--) {
        route.push_back(backward[i]);
    }

    std::cout << "Least distance route: ";

    for (int i = 0; i < static_cast<int>(route.size()); i++) {
        if (i > 0) {
            std::cout << " -> ";
        }

        std::cout << graph.airports[route[i]].code;
    }

    std::cout << '\n';

    std::cout << "Total distance: " << result.distance[destination_index] << std::endl;

    int flight_count = static_cast<int>(route.size()) - 1;

    std::cout << "Flights: " << flight_count << std::endl;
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
        std::string choice;

        //keep showing menu until quit
        while (true) {
            std::cout << "\nAirport Route Explorer\n";
            std::cout << "1. Show outgoing flights\n";
            std::cout << "2. Breadth-first search\n";
            std::cout << "3. Depth-first search\n";
            std::cout << "4. Find route with fewest flights\n";
            std::cout << "5. Rank airport connections\n";
            std::cout << "6. Show airport and flight counts\n";
            std::cout << "7. Find Route with lowest total distance\n";
            std::cout << "0. Quit\n";
            std::cout << "Choose an option: ";

            //end if input closed
            if (!(std::cin >> choice)) {
                break;
            }

            if (choice == "0" || choice == "quit") {
                std::cout << "Goodbye!\n";
                break;
            }

            if (choice == "1") {
                std::string code;

                std::cout << "Airport code: ";
                if (!(std::cin >> code)) {
                    break;
                }

                show_outgoing(graph, code);

            } else if (choice == "2" || choice == "3") {
                std::string code;

                std::cout << "Starting airport: ";
                if (!(std::cin >> code)) {
                    break;
                }

                int source_index = find_airport(graph, code);

                if (source_index == -1) {
                    std::cout << "Unknown airport: " << code << '\n';
                    continue;
                }

                std::vector<int> order;

                if (choice == "2") {
                    BfsResult result =
                        breadth_first(graph, source_index);

                    order = result.order;
                    std::cout << "BFS dequeue order:\n";
                } else {
                    order = depth_first(graph, source_index);
                    std::cout << "DFS first-visit order:\n";
                }

                //print codes in search order
                for (int i = 0; i < static_cast<int>(order.size()); i++) {
                    if (i > 0) {
                        std::cout << ' ';
                    }

                    std::cout << graph.airports[order[i]].code;
                }

                std::cout << '\n';
                std::cout << "Reachable airports (including start): "
                          << order.size() << '\n';

            } else if (choice == "4") {
                std::string source_code;
                std::string destination_code;

                std::cout << "Starting airport: ";
                if (!(std::cin >> source_code)) {
                    break;
                }

                std::cout << "Destination airport: ";
                if (!(std::cin >> destination_code)) {
                    break;
                }

                show_route(graph, source_code, destination_code);

            } else if (choice == "5") {
                show_connection_ranking(graph);

            } else if (choice == "6") {
                std::cout << "Airports: "
                          << graph.airports.size() << '\n';

                std::cout << "Flights: "
                          << graph.flight_count << '\n';

            } else if (choice == "7") {
                std::string source_code;
                std::string destination_code;

                std::cout << "Starting airport: ";
                if (!(std::cin >> source_code)) {
                    break;
                }

                std::cout << "Destination airport: ";
                if (!(std::cin >> destination_code)) {
                    break;
                }

                show_least_distance_route(graph, source_code, destination_code);
                
            } else {
                std::cout << "Invalid option. Choose 0 through 7.\n";
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}