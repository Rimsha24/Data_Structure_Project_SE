#ifndef SMART_ATM_RECENT_STACK_H
#define SMART_ATM_RECENT_STACK_H

#include "../Models/RecentRecord.h"
#include "../Common/constants.h"

class RecentStack {
private:
    RecentRecord data[MAX_RECENT];
    int topIndex;

public:
    RecentStack();
    bool push(RecentRecord record);
    void display();
};

#endif
