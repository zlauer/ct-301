#include <iostream>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include <vector>
#include "element.h"
#include "operation.h"
#include "parser.h"
using namespace std;

//HW3 - remove Element variables when the time calls for it?
string op;
// this is a string meant to hold the entire operation in order to pass into an operation() object
string fullOperation;

// citation found on HW3/doc.md under function's name openFile.
void openFile(string fileName){
    ifstream inFS;
    string fileLine;

    inFS.open(fileName);

    if(!inFS.is_open()){
        cerr << "Error: could not open file " << fileName << "." << endl;
    }

    while (getline(inFS, fileLine))
    {
        // overload of argumentChecker()
        Operation operation(fileLine);
        std::cout << operation << endl;

    }
    if(!inFS.eof()){
        cerr << "uhhh end of file error uhhh" << endl;
    }

    //remembering to close the file
    inFS.close();


}

void argumentChecker(int count, char* arguments[]){
    string fileName;

    if(count == 2){
        fileName = arguments[1];
        openFile(fileName);
    } else {
        for (int i = 1; i < count; i++) {
            fullOperation += arguments[i];

            if (i < count - 1) {
                fullOperation += " ";
            }
        }
    }
    
}

int main(int argc, char* argv[]){

    //this functionality will not be good forever...
    if(argc < 2){
        // end program
        std::cerr << "Error: Not enough arguments entered." << endl;
        exit(1);
    }
    else if (argc > 4)
    {
        std::cerr << "Error: Too many arguments entered." << endl;
        exit(2);
    }

    // HW3 - functionality change
    argumentChecker(argc, argv);

    if(!fullOperation.empty()){
        Operation operation(fullOperation);
        std::cout << operation << endl;
    }

    
    return 0;
}
