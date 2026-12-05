#ifndef SMART_ATM_TRANSACTION_H
#define SMART_ATM_TRANSACTION_H

#include <string>

class Transaction {
public:
    std::string type;
    int amount;
    int otherAccount;
    Transaction *next;

    Transaction(std::string transactionType, int money, int other);
};

#endif
