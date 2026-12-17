#include <iostream>
#include <string>

#include <cli_utils/checker.hpp>

using namespace std;

int get_confirmation(){ // 0 means 'No' and 1 means 'Yes'
    string answer;

    cout << "Do you really want to perform this action ? [Y/n]" << endl;

    cin >> answer;

    if(answer == "Y" || answer == "y"){
        return 1;
    } else if(answer == "n" || answer == "N"){
        return 0;
    } else {
        cout << "Invalid answer" << endl;
        return get_confirmation();
    }
}
