#include "../include/handlers.hpp"
#include "../include/System.hpp"


using namespace std;

Response* MainPage_Handler::callback(Request* req) {
    if (system.is_logged_in()) {
        Response* res = Response::redirect("/home");
        res->setSessionId(system.get_logged_in_user()->get_username());
        return res;
    }
    else {
        Response* res = Response::redirect("/signup");
        return res;
    }

}

Response* HomePage_Handler::callback(Request* req) {
    if (!system.is_logged_in()) {
        Response* res = Response::redirect("/403");
        return res;
    }
	Response* res = new Response;
	res->setHeader("Content-Type", "text/html");
	string username = system.get_logged_in_user()->get_username();
	string html;
	string head;
	string body;

    head = "<head>";
	head += "<title>UTRAVEL &#9992</title>";
	head += "<meta charset=\"UTF-8\">";
	head += "<link rel=\"stylesheet\" href=\"/common.css\">";
    head += "<link rel=\"stylesheet\" href=\"/home.css\">";
	head += "</head>";

    body = "<body>";
    body += "<div class=\"navbar\">";
    body += "<a class=\"active\" href=\"/home\">Home</a>";
    body += "<a href=\"/tickets\">Tickets: </a>";
    body += "<a href=\"/flights\">Fligths: </a>";
    body += "<a href=\"/logout\">LOG OUT</a>";
    body += "</div>";

    body += "<div class=\"profile\">";
    body += "<h1>";
    body += "username: " + username + "</h1>";
    body += "<h2>";
    stringstream wallet_s;
    wallet_s << fixed << setprecision(2) << system.get_logged_in_user()->get_wallet();
    string wallet = wallet_s.str();
    body += "wallet: " + wallet + "</h2>";
    body += "</div>";

    body += "<form action=\"wallet\" , method=\"post\">";
    body += "<div class=\"container\">";
    body += "<label for=\"amount\"><b>amount : </b></label>";
    body += "<input type=\"amount\" placeholder=\"amount ?\" name=\"amount\" required>";
    body += "<button type=\"submit\" >charge</button>";
    body += "</div>";
    body += "</form>";

    body += "</body>";

    html = "<!DOCTYPE html>";
    html += "<html lang=\"en\">" + head + body + "</html>";
	res->setBody(html);
	return res;
}

Response* Signup_Handler::callback(Request* req) {
    string username = req->getBodyParam("username");
    string password = req->getBodyParam("password");
    try {
    system.signup(username, password);
    cout << "username: " << username << ",\tpassword: " << password << endl;
    Response* res = Response::redirect("/home");
    res->setSessionId(username);
    return res;
    
    } catch (Bad_request& e) {
        Response* res = Response::redirect("/signup_inc");
		return res;
    }
}
Response* Login_Handler::callback(Request* req) {
    string username = req->getBodyParam("username");
    string password = req->getBodyParam("password");
    try {
    system.login(username, password);
    cout << "username: " << username << ",\tpassword: " << password << endl;
    Response* res = Response::redirect("/home");
    res->setSessionId(username);//sds'lpsd
    return res;
    
    } catch (Bad_request& e) {
        Response* res = Response::redirect("/login_inc");
		return res;
    }
}
Response* Logout_Handler::callback(Request* req) {
    if (!system.is_logged_in()) {
        Response* res = Response::redirect("/403");
        return res;
    }
    system.logout();
    Response* res = Response::redirect("/login");
    return res;
}
bool can_set_amount(string string_input) {
    int string_size = string_input.size();
    int num_of_point = 0;
    for (int i = 0; i < string_size; i++) {
        if (!isdigit(string_input[i]) && string_input[i] != '.')
            return false;
        if (string_input[i] == '.')
            num_of_point++;
    }
    if (num_of_point > 1)
        return false;
    return true;
}
Response* ChargeWallet_Handler::callback(Request* req) {
    if (!system.is_logged_in()) {
        Response* res = Response::redirect("/403");
        return res;
    }

    string amount_s = req->getBodyParam("amount");
    if (!can_set_amount(amount_s)) {
        Response* res = Response::redirect("/error_home");
        return res;
    }
    
    try {
    double amo = stod(amount_s);
    if (amo <= 0) {
        Response* res = Response::redirect("/error_home");
		return res;
    }
    system.wallet(amo);
    cout << "amount: " << amo << endl;
    Response* res = Response::redirect("/success_home");
    return res;
    } catch (Bad_request& e) {
        Response* res = Response::redirect("/error_home");
		return res;
    }
}

Response* ShowMSG_Success_HomePage_Handler::callback(Request* req) {
    if (!system.is_logged_in()) {
        Response* res = Response::redirect("/403");
        return res;
    }
	Response* res = new Response;
	res->setHeader("Content-Type", "text/html");
	string username = system.get_logged_in_user()->get_username();
	string html;
	string head;
	string body;

    head = "<head>";
	head += "<title>UTRAVEL &#9992</title>";
	head += "<meta charset=\"UTF-8\">";
	head += "<link rel=\"stylesheet\" href=\"/common.css\">";
    head += "<link rel=\"stylesheet\" href=\"/home.css\">";
	head += "</head>";

    body = "<body>";
    body += "<div class=\"navbar\">";
    body += "<a class=\"active\" href=\"/home\">Home</a>";
    body += "<a href=\"/tickets\">Tickets: </a>";
    body += "<a href=\"/flights\">Fligths: </a>";
    body += "<a href=\"/logout\">LOG OUT</a>";
    body += "</div>";

    body += "<div class=\"good_message\">";
    body += "<p>DONE!</p>";
    body += "</div>";

    body += "<div class=\"profile\">";
    body += "<h1>";
    body += "username: " + username + "</h1>";
    body += "<h2>";
    stringstream wallet_s;
    wallet_s << fixed << setprecision(2) << system.get_logged_in_user()->get_wallet();
    string wallet = wallet_s.str();
    body += "wallet: " + wallet + "</h2>";
    body += "</div>";
    body += "<form action=\"wallet\" , method=\"post\">";
    body += "<div class=\"container\">";
    body += "<label for=\"amount\"><b>amount : </b></label>";
    body += "<input type=\"amount\" placeholder=\"amount ?\" name=\"amount\" required>";
    body += "<button type=\"submit\" >charge</button>";
    body += "</div>";
    body += "</form>";
    ;
    
    body += "</body>";

    html = "<!DOCTYPE html>";
    html += "<html lang=\"en\">" + head + body + "</html>";
	res->setBody(html);
	return res;
}

Response* ShowMSG_Erorr_HomePage_Handler::callback(Request* req) {
    if (!system.is_logged_in()) {
        Response* res = Response::redirect("/403");
        return res;
    }
	Response* res = new Response;
	res->setHeader("Content-Type", "text/html");
	string username = system.get_logged_in_user()->get_username();
	string html;
	string head;
	string body;

    head = "<head>";
	head += "<title>UTRAVEL &#9992</title>";
	head += "<meta charset=\"UTF-8\">";
	head += "<link rel=\"stylesheet\" href=\"/common.css\">";
    head += "<link rel=\"stylesheet\" href=\"/home.css\">";
	head += "</head>";

    body = "<body>";
    body += "<div class=\"navbar\">";
    body += "<a class=\"active\" href=\"/home\">Home</a>";
    body += "<a href=\"/tickets\">Tickets: </a>";
    body += "<a href=\"/flights\">Fligths: </a>";
    body += "<a href=\"/logout\">LOG OUT</a>";
    body += "</div>";

    body += "<div class=\"bad_message\">";
    body += "<p>Bad Request!</p>";
    body += "</div>";

    body += "<div class=\"profile\">";
    body += "<h1>";
    body += "username: " + username + "</h1>";
    body += "<h2>";
    stringstream wallet_s;
    wallet_s << fixed << setprecision(2) << system.get_logged_in_user()->get_wallet();
    string wallet = wallet_s.str();
    body += "wallet: " + wallet + "</h2>";
    body += "</div>";

    body += "<form action=\"wallet\" , method=\"post\">";
    body += "<div class=\"container\">";
    body += "<label for=\"amount\"><b>amount : </b></label>";
    body += "<input type=\"amount\" placeholder=\"amount ?\" name=\"amount\" required>";
    body += "<button type=\"submit\" >charge</button>";
    body += "</div>";
    body += "</form>";

    body += "<form action=\"fromTo_filter\" , method=\"post\" , class =\"filter\">";
    body += "<div class=\"container\">";
    body += "<label for=\"origin\"><b>origin : </b></label>";
    body += "<input type=\"filter\" placeholder=\"origin\" name=\"origin\" required>";
    body += "<label for=\"destination\"><b>destination : </b></label>";
    body += "<input type=\"filter\" placeholder=\"destination\" name=\"destination\" required>";
    body += "<button type=\"submit\" >add filter</button>";
    body += "</div>";
    body += "</form>";

    body += "<form action=\"airline_filter\" , method=\"post\" , class =\"filter\">";
    body += "<div class=\"container\">";
    body += "<label for=\"airline\"><b>airline : </b></label>";
    body += "<input type=\"filter\" placeholder=\"airline\" name=\"airline\" required>";
    body += "<button type=\"submit\" >add filter</button>";
    body += "</div>";
    body += "</form>";

 

    
    body += "<form action=\"del_filters\" method=\"post\" class=\"filter\">";
    body += "<button type=\"submit\" >delete filters?</button>";
    body += "</form>";

    body += "</body>";

    html = "<!DOCTYPE html>";
    html += "<html lang=\"en\">" + head + body + "</html>";
	res->setBody(html);
	return res;
}
