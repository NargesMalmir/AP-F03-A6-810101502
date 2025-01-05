/*#ifndef _DISCOUNT_HPP_
#define _DISCOUNT_HPP_

#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

const char CSV_DELIMITER = ',';
const char DISCOUNT_TYPE_DELIMITER = ';';
const char FOOD_DISCOUNT_DELIMITER = '|';
const char FOOD_VALUE_DELIMITER = ':';

const string RESTAURANT_NAME = "restaurant_name";
const string TOTAL_PRICE_DISCOUNT = "total_price_discount";
const string FIRST_ORDER_DISCOUNT = "first_order_discount";
const string FOOD_DISCOUNT = "food_discount";

const int NUMBER_OF_COLUMNS = 4;
const int INVALID = -1;

class Discount {
public:
    Discount(const vector<string>& info);
    virtual ~Discount() = default;
    virtual double calculate_discount(double original_price) const = 0;
    inline string get_type() const { return type; }
    inline double get_value() const { return value; }

protected:
    string type;
    double value;
    int find_index_int_guide(const vector<string>& header, const string& col_name);
};

class Total_Discount : public Discount {
public:
    Total_Discount(const vector<string>& info, const vector<string>& guide);
    double calculate_discount(double original_price) const override;
private:
    double min_purchase;
    void parse_discount_info(const string& discount_str);
};

class First_Discount : public Discount {
public:
    First_Discount(const vector<string>& info, const vector<string>& guide);
    double calculate_discount(double original_price) const override;
private:
    void parse_discount_info(const string& discount_str);
};

class Food_Discount : public Discount {
public:
    Food_Discount(const vector<string>& info, const vector<string>& guide);
    double calculate_discount(double original_price) const override;
    inline const map<string, pair<string, double>>& get_food_discounts() const { return food_discounts; }
private:
    map<string, pair<string, double>> food_discounts;
    void parse_discount_info(const string& discount_str);
};

#endif
*/