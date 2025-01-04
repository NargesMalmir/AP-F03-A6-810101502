#include "Discount.hpp"
#include <sstream>

Discount::Discount(const vector<string>& info) : type(""), value(0.0) {}

int Discount::find_index_int_guide(const vector<string>& header, const string& col_name) {
    for (int i = 0; i < NUMBER_OF_COLUMNS; i++) {
        if (header[i] == col_name) {
            return i;
        }
    }
    return INVALID;
}

Total_Discount::Total_Discount(const vector<string>& info, const vector<string>& guide)
    : Discount(info), min_purchase(0.0) {
    int discount_idx = find_index_int_guide(guide, TOTAL_PRICE_DISCOUNT);
    if (discount_idx != INVALID) {
        parse_discount_info(info[discount_idx]);
    }
}

void Total_Discount::parse_discount_info(const string& discount_str) {
    // Remove square brackets
    string cleaned_str = discount_str.substr(1, discount_str.length() - 2);
   
    stringstream ss(cleaned_str);
    string token;
    vector<string> tokens;

    while (getline(ss, token, DISCOUNT_TYPE_DELIMITER)) {
        tokens.push_back(token);
    }
   
    if (tokens.size() >= 3) {
        type = tokens[0];
        min_purchase = stod(tokens[1]);
        value = stod(tokens[2]);
    }
}

double Total_Discount::calculate_discount(double original_price) const {
    if (original_price >= min_purchase) {
        return (type == "percentage") ? (original_price * value / 100.0) : value;
    }
    return 0.0;
}

First_Discount::First_Discount(const vector<string>& info, const vector<string>& guide)
    : Discount(info) {
    int discount_idx = find_index_int_guide(guide, FIRST_ORDER_DISCOUNT);
    if (discount_idx != INVALID) {
        parse_discount_info(info[discount_idx]);
    }
}

void First_Discount::parse_discount_info(const string& discount_str) {
    // Remove square brackets
    string cleaned_str = discount_str.substr(1, discount_str.length() - 2);
   
    stringstream ss(cleaned_str);
    string token;
    vector<string> tokens;

    while (getline(ss, token, DISCOUNT_TYPE_DELIMITER)) {
        tokens.push_back(token);
    }
   
    if (tokens.size() >= 2) {
        type = tokens[0];
        value = stod(tokens[1]);
    }
}

double First_Discount::calculate_discount(double original_price) const {
    return (type == "percentage") ? (original_price * value / 100.0) : value;
}

Food_Discount::Food_Discount(const vector<string>& info, const vector<string>& guide)
    : Discount(info) {
    int discount_idx = find_index_int_guide(guide, FOOD_DISCOUNT);
    if (discount_idx != INVALID) {
        parse_discount_info(info[discount_idx]);
    }
}

void Food_Discount::parse_discount_info(const string& discount_str) {
    // Remove square brackets
    string cleaned_str = discount_str.substr(1, discount_str.length() - 2);
   
    stringstream ss(cleaned_str);
    string food_info;
   
    while (getline(ss, food_info, FOOD_DISCOUNT_DELIMITER)) {
        size_t type_pos = food_info.find(DISCOUNT_TYPE_DELIMITER);
        if (type_pos != string::npos) {
            string disc_type = food_info.substr(0, type_pos);
            string food_value = food_info.substr(type_pos + 1);
           
            size_t value_pos = food_value.find(FOOD_VALUE_DELIMITER);
            if (value_pos != string::npos) {
                string food_name = food_value.substr(0, value_pos);
                double disc_value = stod(food_value.substr(value_pos + 1));
                food_discounts[food_name] = make_pair(disc_type, disc_value);
            }
        }
    }
}

double Food_Discount::calculate_discount(double original_price) const {
    // Note: This method would need the specific food item to calculate its discount
    // For now, returning 0 as we can't determine which food item without additional info
    return 0.0;
}
	
