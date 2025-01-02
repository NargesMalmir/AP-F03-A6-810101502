#include "User.hpp"

User::User(string username_, string password_)
{
    username = username_;
    password = password_;
    wallet = 0.0;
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

void User::charge_wallet(double amount)
{
    wallet += amount;
}
bool User::has_money (double amount)
{
    if(wallet >= amount)
        return true;
    return false;
}

void User:: print_wallet()
{
    cout << wallet <<endl;
}
void User::pay (double amount)
{
    if(has_money(amount))
        wallet = wallet - amount;
    else
        throw Bad_request();
}