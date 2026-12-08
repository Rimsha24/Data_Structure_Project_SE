#ifndef SMART_ATM_ACCOUNT_SORTER_H
#define SMART_ATM_ACCOUNT_SORTER_H

#include "../Account/Account.h"

#include <vector>

// Returns account indexes ordered from highest balance to lowest balance.
std::vector<int> sortAccountIndicesByBalance(const Account accounts[], int accountCount);

#endif
