#ifndef _USER_HPP_
#define _USER_HPP_

#include "Exceptions.hpp"
#include <string>
using namespace std;

class User
{
    public:
        User(string username_ , string password_);
        ~User();
        string get_username();
        bool check_password(const string& password_);

    private:
        string username;
        string password;
};

#endif