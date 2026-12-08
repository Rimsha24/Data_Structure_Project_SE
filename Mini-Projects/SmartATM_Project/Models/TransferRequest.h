#ifndef SMART_ATM_TRANSFER_REQUEST_H
#define SMART_ATM_TRANSFER_REQUEST_H

class TransferRequest {
public:
    int senderIndex;
    int receiverIndex;
    int amount;

    TransferRequest() {
        senderIndex = 0;
        receiverIndex = 0;
        amount = 0;
    }
};

#endif
