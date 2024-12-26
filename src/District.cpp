#include "District.hpp"

District::District(vector<string> information, vector<string> guide)
{
    // Get the index of the district name and neighbors
    name = information[find_index_int_guide_D(guide, DISTRICT_D)];
    string neighbors_str = information[find_index_int_guide_D(guide, NEIGHBORS)];

    // Parse the neighbors
    parse_neighbors(neighbors_str);
}

District::~District() {}

int District::find_index_int_guide_D(const vector<string>& header, string col_name)
{
    for (int i = 0; i < NUMBER_OF_COLUMN_D; i++) {
        if (header[i] == col_name) {
            return i;
        }
    }
    return INVALID_D;
}

void District::parse_neighbors(const string& neighbors_str)
{
    stringstream ss(neighbors_str);  // Stream the input string
    string neighbor;

    // Read each neighbor until the delimiter is reached
    while (getline(ss, neighbor, NEIGHBOR_DELIMITER)) {
        // Trim whitespace from the neighbor string (optional but recommended)
        size_t first = neighbor.find_first_not_of(" \t");
        size_t last = neighbor.find_last_not_of(" \t");

        if (first != string::npos && last != string::npos) {
            neighbor = neighbor.substr(first, last - first + 1);
        }

        // If neighbor is not an empty string, add it to the vector
        if (!neighbor.empty()) {
            neighbors.push_back(neighbor);
        }
    }
}

void District::print_info()
{
    cout << "District: " << name << endl;
    cout << "Neighbors: ";
    for (size_t i = 0; i < neighbors.size(); i++) {
        if (i > 0) cout << ", ";  // Add commas between neighbors
        cout << neighbors[i];
    }
    cout << endl;
}