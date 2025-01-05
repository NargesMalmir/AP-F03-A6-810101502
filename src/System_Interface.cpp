/*#include <System_Interface.hpp>

System_Interface::~System_Interface()
{
    delete system;
}
System_Interface::System_Interface(const string& restaurant_list, const string& district_list)
{
    system = new System(restaurant_list, district_list);
}

void System_Interface::run()
{
    string input_line;
    while(getline(cin, input_line))
    {
        try
        {
            command_line.clear();
            command_line.str(input_line);
            handle_command();
        }
        catch (const Bad_request& e )
        {
            cout << e.what() << endl;
        }
        catch (const NOT_Found& e)
        {
            cout << e.what() << endl;
        }
        catch (const Permission_denied& e)
        {
            cout << e.what() << endl;
        }

    }
}

void System_Interface:: handle_command()
{
    string request;
    string command;
    command_line >> request;
    command_line >> command;

    if (request == REQ_POST)
    {
        auto iterator = POST_commands.find(command);
        if(iterator == POST_commands.end())
            throw NOT_Found();
        (this->*(iterator->second))();
    }
    else if (request == REQ_GET)
    {
        auto iterator = GET_commands.find(command);
        if(iterator == GET_commands.end())
            throw NOT_Found();
        (this->*(iterator->second))();
    }
    else
        throw Bad_request();
}

void System_Interface::print_successful_message()
{
    cout << M_SUCCESSFUL_COMMAND;
}

bool System_Interface:: cmnd_dlmtr_check()
{
    string dlmtr;
    command_line >> dlmtr;
    if (dlmtr == "")
        return false;
    if (dlmtr != COMMAND_DELIMITER)
        throw Bad_request();
    return true;
}
bool System_Interface::cmnd_end_check()
{
    string end_input;

    command_line >> end_input;
    if(end_input.empty())
        return true;
    return false;
}

bool System_Interface :: check_reapeted_input (const vector<string>& inputs_type)
{
    int size_vec = inputs_type.size();
    for(int i =0; i < size_vec -1; i++)
    {
        for(int j = i+1; j<size_vec; j++)
        {
            if (inputs_type[i] == inputs_type[j])
            return false;
        }
    }
    return true;
}

 bool System_Interface :: has_empty_field(const vector<string>& inputs, const vector<string>& needed_inputs)
{
    unordered_set<string> input_set(inputs.begin(), inputs.end());
    for( string s : needed_inputs)
    {
        if(input_set.find(s)== input_set.end())
        return true;
    }
    return false;
}
void System_Interface::signup()
{
    string input_type;
    string username;
    string password;
    if(!cmnd_dlmtr_check())
        throw Bad_request();
    vector<string> inputs_type;

    for(int i=0; i<2; i++)
    {
        command_line >> input_type;
        inputs_type.push_back(input_type);
        if(input_type == USERNAME)
            username = get_input_value();
        else if (input_type == PASSWORD)
           password = get_input_value();
        else 
            throw Bad_request();
    }
    if(!cmnd_end_check())
        throw Bad_request();
    if(!check_reapeted_input(inputs_type))
        throw Bad_request();
    if(has_empty_field(inputs_type,login_field))
        throw Bad_request();
    system ->signup(username, password);
    print_successful_message();
}
void System_Interface::login()
{
    string input;
    string username;
    string password;
    vector<string> inputs_type;
    if(!cmnd_dlmtr_check())
        throw Bad_request();
    for (int i = 0; i<2; i++)
    {
        command_line >> input;
        inputs_type.push_back(input);
        if(input == USERNAME)
        {
           username = get_input_value();
        }
        else if (input == PASSWORD)
        {
           password = get_input_value();
        }
        else    
            throw Bad_request();
    }
    if(!cmnd_end_check())
        throw Bad_request();
    if (!check_reapeted_input(inputs_type))
        throw Bad_request();
    if (has_empty_field(inputs_type,login_field))
        throw Bad_request();
    system -> login (username, password);
    print_successful_message();
}
string System_Interface::get_input_value()
{
    char quote_char;
    string temp_input;
    command_line >> quote_char;
    if(quote_char != QUOTE_CHAR)
    throw Bad_request();
    getline(command_line,temp_input,QUOTE_CHAR);
    return temp_input;
}

void System_Interface :: logout()
{   
     if(!cmnd_dlmtr_check())
        throw Bad_request();
    system->logout();
    print_successful_message();
}
double System_Interface::set_amount()
{
    string string_input;
    command_line >> string_input;
    int string_size = string_input.size();
    int num_of_point = 0;
    for (int i = 0; i < string_size; i++)
    {
        if (string_input[i] > '9' && string_input[i] < '0' && string_input[i] != '.')
            throw NOT_Found();
        if (string_input [i] == '.')
            num_of_point++;
    }
    if (num_of_point > 1)
        throw Bad_request();
    double input = stod (string_input);
    return input;
}

void System_Interface::get_restaurant()
{
   
    if (!cmnd_dlmtr_check())
        throw Bad_request();
    system -> get_restaurants();
    
}
void System_Interface:: get_district()
{
        if (!cmnd_dlmtr_check())
            throw Bad_request();
        system -> get_districts();
}

void System_Interface :: wallet()
{
    if(!cmnd_dlmtr_check())
        throw Bad_request();
    string input;
    command_line >> input;
    if(input != AMOUNT)
        throw Bad_request();

    double amount = set_amount();
    if(amount <= 0)
        throw Bad_request();

    if(!cmnd_end_check())
        throw Bad_request();

    system -> wallet(amount);
    print_successful_message();
}

void System_Interface :: show_budget()
{
     if(!cmnd_dlmtr_check())
        throw Bad_request();
    system->show_wallet();
}
*/