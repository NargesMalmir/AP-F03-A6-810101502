#include<iostream>
#include"System_Interface.hpp"
using namespace std;

int main(int argc, char* argv[]){
    if (argc < 2)
    {
        cerr << "NO FILE\n";
        exit(EXIT_FAILURE);
    }
    System_Interface UTASTE(argv[1]);
    UTASTE.run();
    return 0;

    
    
}