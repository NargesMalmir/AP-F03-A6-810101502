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
    for (District* d : districts)
    delete d;
    districts.clear();

}
System::System(const string& restaurant_list, const string& district_list)
{
    num_of_users = 0;
    logged_in_user = nullptr;
    num_of_restaurants = 0;
    read_restaurant_list(restaurant_list);
    num_of_districts = 0;
    read_district_list(district_list);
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
void System::read_district_list(const string& district_list)
{
    string line;
    fstream fin;
    fin.open(district_list, ios::in);
    if(!fin.is_open())
    {
       cout<<"could not open file"<<endl;
    }
    if(!getline(fin,line))
    {
        fin.close();
        cout<<"empty ditrict list"<<endl;
    }
    District* new_district;
    getline(fin,line);
    vector<string> header = split (line, CSV_DELIMITER_D);
    while(getline(fin,line))
    {
        num_of_districts++;
        new_district = new District(split(line, CSV_DELIMITER_D), header);
        districts.push_back(new_district);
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

void System::wallet(double amount)
{
    if(logged_in_user == nullptr)
        throw Permission_denied();
    logged_in_user -> charge_wallet(amount);
}

void System::show_wallet()
{
    if(logged_in_user == nullptr)
        throw Permission_denied();
    logged_in_user -> print_wallet();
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
void System::get_districts()
{
    if(logged_in_user == nullptr)
    throw Permission_denied();
    bool has_district = false;
    for(District* district: districts)
    {
        has_district = true;
        district -> print_info();
    }
    if(!has_district)
        cout << M_EMPTY_LIST;
}