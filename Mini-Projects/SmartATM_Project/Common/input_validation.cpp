#include "input_validation.h"

#include <iostream>
#include <limits>

using namespace std;

int readNumber() {
    int value;
    while (!(cin >> value)) {
        cout << "Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return value;
}
