#include "RecentStack.h"

#include <iostream>

using namespace std;

RecentStack::RecentStack() {
    topIndex = -1;
}

bool RecentStack::push(RecentRecord record) {
    if (topIndex == MAX_RECENT - 1) {
        cout << "Recent transaction stack is full.\n";
        return false;
    }

    data[++topIndex] = record;
    return true;
}

void RecentStack::display() {
    if (topIndex == -1) {
        cout << "No recent transactions.\n";
        return;
    }

    cout << "\n===== RECENT TRANSACTIONS =====\n";
    for (int i = topIndex; i >= 0; i--) {
        cout << "Account: " << data[i].accountNumber << " | "
             << data[i].type << " | Rs. " << data[i].amount << "\n";
    }
}
