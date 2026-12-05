#include "Transaction.h"

Transaction::Transaction(std::string transactionType, int money, int other) {
    type = transactionType;
    amount = money;
    otherAccount = other;
    next = NULL;
}
