#include "Restaurant.hpp"

Restaurant::Restaurant(vector<string> information, vector<string>guide)
{
    name = information[find_index_int_guide(guide,NAME)];
    district = information[find_index_int_guide(guide,DISTRICT)];
    opening_time = stoi(information[find_index_int_guide(guide,OPENING_TIME)]);
    closing_time = stoi(information[find_index_int_guide(guide,CLOSING_TIME)]);
    number_of_tables = stoi(information[find_index_int_guide(guide,NUMBER_OF_TABLES)]);
    string foods_str = information [find_index_int_guide(guide, FOODS)];
    parse_foods(foods_str);
}

Restaurant::~Restaurant(){};

void Restaurant::parse_foods(const string& foods_str)
{
    stringstream ss(foods_str);
    string food_item;
    while(getline(ss,food_item,FOOD_DELIMITER))
    {
        size_t delimiter_pos = food_item.find(FOOD_PRICE_DELIMITER);
        if(delimiter_pos != string::npos)
        {
            string food_name = food_item.substr(0,delimiter_pos);
            double price = stod(food_item.substr(delimiter_pos+1));
            foods[food_name] = price;
        }
    }
}
int Restaurant::find_index_int_guide(const vector<string>& header, string col_name)
{
    for(int i = 0; i < NUMBER_OF_COLUMN; i++)
        if (header[i]== col_name)
            return i;
    return INVALID;
}


void Restaurant::print_info()
{
    cout << "Restaurant: " << name << endl;
    cout << "District: " << district << endl;
   
    
    
    bool first_item = true;
    for (const auto& item : foods) {
        if (!first_item) {
            cout << ", ";
        }
        cout << item.first << "(" << fixed  << item.second << ")";
        first_item = false;
    }
    cout << endl;
}