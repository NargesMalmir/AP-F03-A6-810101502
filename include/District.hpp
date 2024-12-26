#ifndef _DISTRICT_HPP_
#define _DISTRICT_HPP_

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>

using namespace std;

const char CSV_DELIMITER_D= ',';  
const char NEIGHBOR_DELIMITER = ',';  
const int NUMBER_OF_COLUMN_D = 2;  
const string DISTRICT_D = "district";
const string NEIGHBORS = "neighbors";
const int INVALID_D = -1;

class District {
public:
    District(vector<string> information, vector<string> guide);
    ~District();

    void print_info();
    inline string get_district_name() { return name; };
    inline const vector<string>& get_neighbors() const { return neighbors; }

private:
    string name;
    vector<string> neighbors;  // Changed to vector

    int find_index_int_guide_D(const vector<string>& header, string col_name);
    void parse_neighbors(const string& neighbors_str);
};

#endif
