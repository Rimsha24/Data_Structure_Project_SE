#include "TransferQueue.h"

TransferQueue::TransferQueue() {
    frontIndex = 0;
    rearIndex = -1;
    itemCount = 0;
}

bool TransferQueue::add(TransferRequest request) {
    if (itemCount == MAX_QUEUE) {
        return false;
    }

    rearIndex = (rearIndex + 1) % MAX_QUEUE;
    data[rearIndex] = request;
    itemCount++;
    return true;
}

bool TransferQueue::remove(TransferRequest &request) {
    if (itemCount == 0) {
        return false;
    }

    request = data[frontIndex];
    frontIndex = (frontIndex + 1) % MAX_QUEUE;
    itemCount--;
    return true;
}

bool TransferQueue::isEmpty() {
    return itemCount == 0;
}
