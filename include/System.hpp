#ifndef _SYSTEM_INTERFACE_HPP_
#define _SYSTEM_HPP_

#include "Exceptions.hpp"
#include "User.hpp"
#include <vector>
#include <fstream>
#include <sstream>

const string M_SUCCESSFUL_COMMAND = "OK\n";
const string M_EMPTY_LIST = "EMPTY\n";

class System 
{
    public:
    ~System();
    System();

    void signup(const string& username, const string&password);
    void login(const string& username, const string& password);
    void logout();

    private:
    int num_of_users;
    vector<User*> users;
    User* logged_in_user;
    vector<string> split(const string&line , char delimiter);
    bool taken_username(const string& username);
    User* find_user(const string& username);

};
#endif