#ifndef _SYSTEM_HPP_
#define _SYSTEM_HPP_

#include "Exceptions.hpp"
#include "User.hpp"
#include "Restaurant.hpp"
#include "District.hpp"
#include <vector>
#include <fstream>
#include <algorithm>
#include <unordered_map>
#include <sstream>

const string M_SUCCESSFUL_COMMAND = "OK\n";
const string M_EMPTY_LIST = "EMPTY\n";

class System 
{
    public:
    ~System();
    System(const string& restaurant_list, const string& district_list);

    void signup(const string& username, const string&password);
    void login(const string& username, const string& password);
    void logout();
    void wallet(double amount);
    void get_restaurants();
    void get_districts();
    void show_wallet();
    inline bool is_logged_in() {return logged_in_user;}
    inline User* get_logged_in_user(){return logged_in_user;}

    private:
    int num_of_users;
    int num_of_restaurants;
    int num_of_districts;

    vector<User*> users;
    vector<Restaurant*> restaurants;
    vector<District*> districts;
    User* logged_in_user;

    vector<string> split(const string&line , char delimiter);
    bool taken_username(const string& username);
    User* find_user(const string& username);
    void read_restaurant_list(const string& restaurant_list);
    void read_district_list(const string& districts_list);
    
  

};
#endif