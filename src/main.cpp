#include<iostream>
#include"System_Interface.hpp"
using namespace std;

int main(int argc, char* argv[]){
    if (argc < 3)
    {
        cerr << "NO FILE\n";
        exit(EXIT_FAILURE);
    }
    System_Interface UTASTE(argv[1], argv[2]);
    UTASTE.run();
    return 0;

    
    
}