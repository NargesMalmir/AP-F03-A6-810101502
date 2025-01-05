/*#ifndef _System_Interface_INTERFACE_HPP_
#define _System_Interface_INTERFACE_HPP_

#include <System.hpp>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <sstream>

using namespace std;

const string REQ_GET = "GET";
const string REQ_POST = "POST";
const string REQ_DELETE = "DELETE";
const string COMMAND_DELIMITER = "?";
const char QUOTE_CHAR = '"';


const string SIGNUP = "signup";
const string LOGIN = "login";
const string LOGOUT = "logout";
const string USERNAME = "username";
const string PASSWORD = "password";
const string RESTAURANTS = "restaurants";
const string DISTRICTS = "districts";
const string INCREASE_BUDGET = "increase_budget";
const string AMOUNT = "amount";
const string SHOW_BUDGET = "show_budget";


class System_Interface
{
public:
    ~System_Interface();
    System_Interface(const string& restaurant_list, const string& district_list);
    void run();
private:
    System* system;
    stringstream command_line;
    void handle_command();
    bool cmnd_dlmtr_check();
    bool cmnd_end_check();
    void signup();
    void login();
    bool check_reapeted_input(const vector<string>& inputs_type);
    void print_successful_message();
    bool has_empty_field(const vector<string>& inputs, const vector<string>& needed_inputs);
    string get_input_value();
    void get_restaurant();
    void get_district();
    void logout();
    double set_amount();
    void wallet();
    void show_budget();

    const vector<string> signup_field = {USERNAME, PASSWORD};
    const vector<string> login_field = {USERNAME, PASSWORD};

    typedef void(System_Interface:: *call_func_ptr)();

    const unordered_map<string, call_func_ptr> POST_commands =
    {
        {SIGNUP, &System_Interface::signup},
        {LOGIN, &System_Interface::login},
        {LOGOUT, &System_Interface::logout},
        {INCREASE_BUDGET, &System_Interface::wallet}
    };
    const unordered_map<string, call_func_ptr> GET_commands =
    {
        {RESTAURANTS, &System_Interface::get_restaurant},
        {DISTRICTS, &System_Interface::get_district},
        {SHOW_BUDGET, &System_Interface::show_budget},
        
        
    };


    
};
#endif*/