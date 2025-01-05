#ifndef _USER_HPP_
#define _USER_HPP_

#include "Exceptions.hpp"
#include <string>
#include <iostream>

using namespace std;

class User
{
    public:
        User(string username_ , string password_);
        ~User();
        string get_username();
        bool check_password(const string& password_);
        void charge_wallet(double amount);
        void pay(double amount);
        inline double get_wallet(){return wallet;}
       

    private:
        string username;
        string password;
        double wallet;
        bool has_money(double amount);
};

#endif