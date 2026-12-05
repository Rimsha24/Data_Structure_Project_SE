#include "Account.h"

#include <iostream>

using namespace std;

Account::Account() {
    accountNumber = 0;
    pin = 0;
    bank = 0;
    balance = 0;
    historyHead = NULL;
}

void Account::setDetails(int number, int password, int bankCode, int money) {
    accountNumber = number;
    pin = password;
    bank = bankCode;
    balance = money;
}

// Add a transaction at the beginning of the linked list.
void Account::addHistory(string type, int amount, int otherAccount) {
    Transaction *node = new Transaction(type, amount, otherAccount);
    node->next = historyHead;
    historyHead = node;
}

// Traverse the linked list to display transaction history.
void Account::showHistory() {
    Transaction *current = historyHead;
    if (current == NULL) {
        cout << "No transactions yet.\n";
        return;
    }

    cout << "\n===== YOUR TRANSACTION HISTORY =====\n";
    while (current != NULL) {
        cout << current->type << " - Rs. " << current->amount;
        if (current->otherAccount != 0) {
            cout << " - Other account: " << current->otherAccount;
        }
        cout << endl;
        current = current->next;
    }
}
