#include "User.hpp"

User::User(string username_, string password_)
{
    username = username_;
    password = password_;
}
User::~User(){};

string User::get_username()
{
    return username;
}

bool User::check_password(const string& password_)
{
    if (password_ == password)
        return true;
    return false;
}