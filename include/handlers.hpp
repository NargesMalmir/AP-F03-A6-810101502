#ifndef _HANDLERS_HPP_
#define _HANDLERS_HPP_
#include "../server/server.hpp"
#include "../include/System.hpp"
#include <cstdlib> 
#include <iostream>

class My_Request_Handlers : public RequestHandler 
{
public:
    My_Request_Handlers(System& sys) : system(sys) {}
    virtual Response* callback(Request *) = 0;
protected:
    System& system;
};

class MainPage_Handler : public My_Request_Handlers 
{
public:
    using My_Request_Handlers::My_Request_Handlers;
    Response* callback(Request*);
};

class HomePage_Handler : public My_Request_Handlers 
{
    using My_Request_Handlers::My_Request_Handlers;
    Response* callback(Request*); 
};
class ShowMSG_Success_HomePage_Handler : public My_Request_Handlers 
{
    using My_Request_Handlers::My_Request_Handlers;
    Response* callback(Request*); 
};
class ShowMSG_Erorr_HomePage_Handler : public My_Request_Handlers 
{
    using My_Request_Handlers::My_Request_Handlers;
    Response* callback(Request*); 
};

class Signup_Handler : public My_Request_Handlers 
{
public:
    using My_Request_Handlers::My_Request_Handlers;
    Response* callback(Request*);
};
class Login_Handler : public My_Request_Handlers 
{
public:
    using My_Request_Handlers::My_Request_Handlers;
    Response* callback(Request*);
};
class Logout_Handler : public My_Request_Handlers 
{
public:
    using My_Request_Handlers::My_Request_Handlers;
    Response* callback(Request*);
};

class ChargeWallet_Handler : public My_Request_Handlers{
    
public:
    using My_Request_Handlers::My_Request_Handlers;
    Response* callback(Request*);
};



#endif