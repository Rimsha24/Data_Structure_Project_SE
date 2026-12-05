#ifndef SMART_ATM_RECENT_RECORD_H
#define SMART_ATM_RECENT_RECORD_H

#include <string>

class RecentRecord {
public:
    int accountNumber;
    std::string type;
    int amount;

    RecentRecord() {
        accountNumber = 0;
        type = "";
        amount = 0;
    }
};

#endif
