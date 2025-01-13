#include "../include/handlers.hpp"
#include "../include/System.hpp"
#include "../include/my_server.hpp"

#include <cstdlib>
#include <ctime>  
#include <iostream>

using namespace std;

int main(int argc, char *argv[]) 
{
  srand(time(NULL));
  
  try {
    if (argc < 3) 
    {
      cerr << "no flight file!"<< endl;
      exit(EXIT_FAILURE);
    }
    System UTaste(argv[1], argv[2]);
    MyServer server(argc > 3 ? atoi(argv[3]) : 5000);

    server.get("/common.css", new ShowPage("static/common.css"));
    server.get("/home.css", new ShowPage("static/home.css"));
    server.get("/error.css", new ShowPage("static/error/error.css"));
    server.get("/Tab.css", new ShowPage("static/Tab.css"));

    server.get("/", new MainPage_Handler(UTaste));
    server.get("/home", new HomePage_Handler(UTaste));
    server.get("/error_home", new ShowMSG_Erorr_HomePage_Handler(UTaste));
    server.get("/success_home", new ShowMSG_Success_HomePage_Handler(UTaste));

    server.get("/signup", new ShowPage("static/signup/signup.html"));
    server.get("/signup_inc", new ShowPage("static/signup/signup_inc.html"));
    server.post("/signup", new Signup_Handler(UTaste));

    server.get("/login", new ShowPage("static/login/login.html"));
    server.get("/login_inc", new ShowPage("static/login/login_inc.html"));
    server.post("/login", new Login_Handler(UTaste));
    server.get("/logout", new Logout_Handler(UTaste));
    
    server.post("/wallet", new ChargeWallet_Handler(UTaste));

    
    server.setNotFoundErrPage("static/error/404.html");
    server.get("/404", new ShowPage("static/error/404.html"));
    server.get("/400", new ShowPage("static/error/400.html"));
    server.get("/403", new ShowPage("static/error/403.html"));
    
    server.run();
  }
  catch (Server::Exception& e) 
  {
    cerr << e.getMessage() << endl;
  }
  catch (...) 
  {
    Response::redirect("/");
  }
}
