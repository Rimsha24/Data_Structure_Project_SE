#ifndef SMART_ATM_TRANSFER_QUEUE_H
#define SMART_ATM_TRANSFER_QUEUE_H

#include "../Models/TransferRequest.h"
#include "../Common/constants.h"

class TransferQueue {
private:
    TransferRequest data[MAX_QUEUE];
    int frontIndex;
    int rearIndex;
    int itemCount;

public:
    TransferQueue();
    bool add(TransferRequest request);
    bool remove(TransferRequest &request);
    bool isEmpty();
};

#endif
