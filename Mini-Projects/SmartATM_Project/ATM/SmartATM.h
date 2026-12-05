#ifndef SMART_ATM_SMART_ATM_H
#define SMART_ATM_SMART_ATM_H

#include "../Account/Account.h"
#include "../Queue/TransferQueue.h"
#include "../Stack/RecentStack.h"

#include <string>

class SmartATM {
private:
    Account accounts[MAX_ACCOUNTS];
    int accountCount;
    TransferQueue pendingTransfers;
    RecentStack recentTransactions;

    std::string bankName(int bankCode);
    int chooseBank();
    int findAccount(int number, int bankCode);
    void saveRecent(int accountNumber, std::string type, int amount);
    int login();
    void checkBalance(int index);
    void deposit(int index);
    void withdraw(int index);
    void requestTransfer(int senderIndex);
    void processPendingTransfers();
    void changePin(int index);
    void sortAccounts();
    void customerMenu(int index);

public:
    SmartATM();
    void run();
};

#endif
