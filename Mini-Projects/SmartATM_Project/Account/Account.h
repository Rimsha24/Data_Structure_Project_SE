#ifndef SMART_ATM_ACCOUNT_H
#define SMART_ATM_ACCOUNT_H

#include "../LinkedList/Transaction.h"

#include <string>

class Account {
public:
    int accountNumber;
    int pin;
    int bank;
    int balance;
    Transaction *historyHead;

    Account();
    void setDetails(int number, int password, int bankCode, int money);
    void addHistory(std::string type, int amount, int otherAccount);
    void showHistory();
};

#endif
