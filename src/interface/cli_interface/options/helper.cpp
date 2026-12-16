#include <iostream>

using namespace std;

void print_help(){
    cout << endl << "Welcome to the helper for [Git-Stalker]. You will find the available flags and their description as well as some usage examples for [Git-Stalker]" << endl << endl;
    cout << "\t--get-target\t" << "[r/F/f] [<origin>] Gives the mapping target of the <origin> repository (r), file (F) or function (f). "<< endl;
    cout << "\t            \t" << "Repository take the relative access path to the origin." << endl;
    cout << "\t            \t" << "File, the relative path to the origin file." << endl;
    cout << "\t            \t" << "Function takes the file path and origin function name." << endl;
    cout << "\t--help, -h  \t" << "Displays this helper." << endl;
    cout << "\t--verbose X \t" << "Set the verbosity for the logs. X must be between 0 and 2." << endl;
    cout << "\t--clean-logs\t" << "Clean the logs created by Git-Stalker" << endl;
    cout << "\t--drop      \t" << "[<repo>] Delete the current mappings of 'repo'." << endl;
    cout << "\t--drop-all  \t" << "Drop all the mappings saved on the machine." << endl;
}