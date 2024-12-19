#include "System.hpp"
#include <iostream>

System::~System()
{
    for (User* u : users)
    delete u;
    users.clear();
    for (Restaurant* r : restaurants)
    delete r;
    restaurants.clear();

}
System::System(const string& restaurant_list)
{
    num_of_users = 0;
    logged_in_user = nullptr;
    num_of_restaurants = 0;
    read_restaurant_list(restaurant_list);
}
void System::read_restaurant_list(const string& restaurant_list)
{
    string line;
    fstream fin;
    fin.open(restaurant_list, ios::in);
    Restaurant* new_restaurant;
    getline(fin,line);
    vector<string> header = split (line, CSV_DELIMITER);
    while(getline(fin,line))
    {
        num_of_restaurants++;
        new_restaurant = new Restaurant(split(line, CSV_DELIMITER), header);
        restaurants.push_back(new_restaurant);
    }
}
vector <string> System:: split(const string& line , char delimiter)
{
    stringstream s(line);
    vector<string> list;
    string block;
    while(getline(s,block,delimiter))
        list.push_back(block);
    return list;
}

bool System::taken_username(const string& username)
{
    if(find_user(username) == nullptr)
        return false;
    return true;
}
User* System::find_user(const string& username)
{
    for(User* u: users)
        if (u->get_username() == username)
        return u;
    return nullptr;
}

void System::signup(const string& username, const string& password)
{   
    if (logged_in_user != nullptr)
        throw  Permission_denied();
    if(taken_username(username))
        throw Bad_request();
    User* new_user = new User(username, password);
    users.push_back(new_user);
    logged_in_user = new_user;
}

void System:: login (const string& username, const string& password)
{   
    if (logged_in_user != nullptr)
        throw  Permission_denied();
    User* login_user = find_user(username);
     
    if(login_user == nullptr)
        throw NOT_Found();
    if(!login_user ->check_password(password))
        throw Permission_denied();
    logged_in_user = login_user;
}


void System::logout()
{
    if(logged_in_user == nullptr)
        throw Permission_denied();
    logged_in_user = nullptr;
}

void System::get_restaurants()
{
    if(logged_in_user == nullptr)
    throw Permission_denied();
    bool has_restaurant = false;
    for(Restaurant* restaurant: restaurants)
    {
        has_restaurant = true;
        restaurant -> print_info();
    }
    if(!has_restaurant)
        cout << M_EMPTY_LIST;
}