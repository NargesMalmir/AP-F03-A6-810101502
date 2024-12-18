#include "Restaurant.hpp"

Restaurant::Restaurant(vector<string> information, vector<string>guide)
{
    name = information[find_index_int_guide(guide,NAME)];
    opening_time = stoi(information[find_index_int_guide(guide,OPENING_TIME)]);
    closing_time = stoi(information[find_index_int_guide(guide,CLOSING_TIME)]);
    number_of_tables = stoi(information[find_index_int_guide(guide,NUMBER_OF_TABLES)]);
}

Restaurant::~Restaurant(){};

int Restaurant::find_index_int_guide(const vector<string>& header, string col_name)
{
    for(int i = 0; i < NUMBER_OF_COLUMN; i++)
        if (header[i]== col_name)
            return i;
    return INVALID;
}

void Restaurant::print_info()
{
    cout << name << opening_time << closing_time << number_of_tables << endl;
}