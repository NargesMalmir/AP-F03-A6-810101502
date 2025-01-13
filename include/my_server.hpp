#ifndef _MY_SERVER_HPP_
#define _MY_SERVER_HPP_

#include "../server/server.hpp"

class MyServer : public Server 
{
public:
    MyServer(int port = 5000);
};

#endif