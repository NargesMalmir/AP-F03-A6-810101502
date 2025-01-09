#ifndef _RESTAURANT_HPP_
#define _RESTAURANT_HPP_

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <map>


using namespace std;

const char CSV_DELIMITER = ',';
const char FOOD_PRICE_DELIMITER = ':';
const char FOOD_DELIMITER = ';';
const int NUMBER_OF_COLUMN = 6;
const string NAME = "name";
const string DISTRICT = "district";
const string FOODS ="foods";
const string OPENING_TIME = "opening_time";
const string CLOSING_TIME = "closing_time";
const string NUMBER_OF_TABLES = "number_of_tables";
const int SET_PRECISION = 2;
const int INVALID = -1;

class Restaurant 
{   
public:
    Restaurant(vector <string> information,vector<string>guide);
    ~Restaurant();

    void print_info();
    inline string get_rest_name(){return name;};
    inline string get_district(){return district;}
    inline int get_opening_time(){return opening_time;}
    inline int get_closing_time(){return closing_time;}
    inline int get_num_tables(){return number_of_tables;}
    inline const map<string, double> &get_menu() const {return foods;}
    

private:
    string name;
    string district;
    int opening_time;
    int closing_time;
    int number_of_tables;
    map<string,double> foods;
    
    int find_index_int_guide(const vector<string>& header, string col_name);
    void parse_foods(const string& foods_str);
};
#endif