#include "SmartATM.h"

#include "../Common/constants.h"
#include "../Common/input_validation.h"
#include "../Sorting/AccountSorter.h"

#include <iostream>
#include <vector>

using namespace std;

// Return a bank name from its bank code.
string SmartATM::bankName(int bankCode) {
    if (bankCode == 1) return "HBL";
    if (bankCode == 2) return "Meezan Bank";
    if (bankCode == 3) return "UBL";
    if (bankCode == 4) return "MCB";
    return "Unknown";
}

// Display the bank menu and validate the selection.
int SmartATM::chooseBank() {
    int choice;
    cout << "\nSelect Bank\n";
    cout << "1. HBL\n";
    cout << "2. Meezan Bank\n";
    cout << "3. UBL\n";
    cout << "4. MCB\n";
    cout << "Enter bank choice: ";
    choice = readNumber();

    while (choice < 1 || choice > 4) {
        cout << "Please choose from 1 to 4: ";
        choice = readNumber();
    }
    return choice;
}

// Search for an account using its number and bank code.
int SmartATM::findAccount(int number, int bankCode) {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber == number && accounts[i].bank == bankCode) {
            return i;
        }
    }
    return -1;
}

// Save a transaction in the recent-transactions stack.
void SmartATM::saveRecent(int accountNumber, string type, int amount) {
    RecentRecord record;
    record.accountNumber = accountNumber;
    record.type = type;
    record.amount = amount;
    recentTransactions.push(record);
}

// Log in to a customer account.
int SmartATM::login() {
    int bankCode = chooseBank();
    cout << "Enter account number: ";
    int number = readNumber();
    int index = findAccount(number, bankCode);

    if (index == -1) {
        cout << "Account not found.\n";
        return -1;
    }

    for (int attempt = 1; attempt <= 3; attempt++) {
        cout << "Enter PIN: ";
        int enteredPin = readNumber();
        if (enteredPin == accounts[index].pin) {
            cout << "Login successful.\n";
            return index;
        }
        cout << "Incorrect PIN.\n";
    }

    cout << "Login failed.\n";
    return -1;
}

// Display the current account balance.
void SmartATM::checkBalance(int index) {
    cout << "Your current balance is Rs. " << accounts[index].balance << "\n";
}

// Deposit money into an account.
void SmartATM::deposit(int index) {
    cout << "Enter deposit amount: Rs. ";
    int amount = readNumber();
    if (amount <= 0) {
        cout << "Amount must be greater than zero.\n";
        return;
    }

    accounts[index].balance += amount;
    accounts[index].addHistory("Deposit", amount, 0);
    saveRecent(accounts[index].accountNumber, "Deposit", amount);
    cout << "Deposit successful.\n";
    checkBalance(index);
}

// Withdraw money from an account.
void SmartATM::withdraw(int index) {
    cout << "Enter withdrawal amount: Rs. ";
    int amount = readNumber();
    if (amount <= 0 || amount > accounts[index].balance) {
        cout << "Invalid amount or insufficient balance.\n";
        return;
    }

    accounts[index].balance -= amount;
    accounts[index].addHistory("Withdrawal", amount, 0);
    saveRecent(accounts[index].accountNumber, "Withdrawal", amount);
    cout << "Withdrawal successful.\n";
    cout << "Please collect your cash.\n";
    checkBalance(index);
}

// Add a transfer request to the pending-transfer queue.
void SmartATM::requestTransfer(int senderIndex) {
    int receiverBank = chooseBank();
    cout << "Enter receiver account number: ";
    int receiverNumber = readNumber();
    int receiverIndex = findAccount(receiverNumber, receiverBank);

    if (receiverIndex == -1 || receiverIndex == senderIndex) {
        cout << "Receiver account is invalid.\n";
        return;
    }

    cout << "Enter transfer amount: Rs. ";
    int amount = readNumber();
    if (amount <= 0 || amount > accounts[senderIndex].balance) {
        cout << "Invalid amount or insufficient balance.\n";
        return;
    }

    TransferRequest request;
    request.senderIndex = senderIndex;
    request.receiverIndex = receiverIndex;
    request.amount = amount;

    if (pendingTransfers.add(request)) {
        cout << "Transfer request added to pending queue.\n";
    } else {
        cout << "Transfer queue is full.\n";
    }
}

// Process pending transfers in FIFO order using the queue.
void SmartATM::processPendingTransfers() {
    if (pendingTransfers.isEmpty()) {
        cout << "There are no pending transfers.\n";
        return;
    }

    TransferRequest request;
    int processed = 0;
    cout << "\nProcessing pending transfers...\n";

    while (pendingTransfers.remove(request)) {
        int sender = request.senderIndex;
        int receiver = request.receiverIndex;
        int amount = request.amount;

        if (accounts[sender].balance < amount) {
            cout << "Transfer failed: insufficient balance.\n";
        } else {
            accounts[sender].balance -= amount;
            accounts[receiver].balance += amount;
            accounts[sender].addHistory("Transfer sent", amount, accounts[receiver].accountNumber);
            accounts[receiver].addHistory("Transfer received", amount, accounts[sender].accountNumber);
            saveRecent(accounts[sender].accountNumber, "Transfer sent", amount);
            saveRecent(accounts[receiver].accountNumber, "Transfer received", amount);
            cout << "Rs. " << amount << " transferred successfully.\n";
        }
        processed++;
    }

    cout << processed << " transfer request(s) processed.\n";
}

// Change the PIN of the logged-in account.
void SmartATM::changePin(int index) {
    cout << "Enter current PIN: ";
    int oldPin = readNumber();
    if (oldPin != accounts[index].pin) {
        cout << "Incorrect current PIN.\n";
        return;
    }

    cout << "Enter new 4-digit PIN: ";
    int newPin = readNumber();
    if (newPin < 1000 || newPin > 9999) {
        cout << "PIN must contain 4 digits.\n";
        return;
    }

    cout << "Confirm new PIN: ";
    int confirmPin = readNumber();
    if (newPin != confirmPin) {
        cout << "PINs do not match.\n";
        return;
    }

    accounts[index].pin = newPin;
    cout << "PIN changed successfully.\n";
}

// Use the separate bubble-sort module to sort accounts by balance.
void SmartATM::sortAccounts() {
    vector<int> order = sortAccountIndicesByBalance(accounts, accountCount);

    cout << "\n===== ACCOUNTS SORTED BY BALANCE =====\n";
    for (int i = 0; i < accountCount; i++) {
        int index = order[i];
        cout << accounts[index].accountNumber << " - "
             << bankName(accounts[index].bank) << " - Rs. "
             << accounts[index].balance << "\n";
    }
}

// Display the customer menu.
void SmartATM::customerMenu(int index) {
    int choice;
    do {
        cout << "\n========== CUSTOMER MENU ==========\n";
        cout << "Account: " << accounts[index].accountNumber
             << " (" << bankName(accounts[index].bank) << ")\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Transfer Money\n";
        cout << "5. Transaction History\n";
        cout << "6. Change PIN\n";
        cout << "7. Logout\n";
        cout << "Enter choice: ";
        choice = readNumber();

        switch (choice) {
            case 1:
                checkBalance(index);
                break;
            case 2:
                deposit(index);
                break;
            case 3:
                withdraw(index);
                break;
            case 4:
                requestTransfer(index);
                break;
            case 5:
                accounts[index].showHistory();
                break;
            case 6:
                changePin(index);
                break;
            case 7:
                cout << "Logged out successfully.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 7);
}

// Constructor with sample accounts.
SmartATM::SmartATM() {
    accountCount = 8;
    accounts[0].setDetails(1101, 1357, 1, 25000);
    accounts[1].setDetails(1102, 2468, 1, 18000);
    accounts[2].setDetails(2201, 3579, 2, 32000);
    accounts[3].setDetails(2202, 4680, 2, 21000);
    accounts[4].setDetails(3301, 5791, 3, 28000);
    accounts[5].setDetails(3302, 6802, 3, 15000);
    accounts[6].setDetails(4401, 7913, 4, 35000);
    accounts[7].setDetails(4402, 8024, 4, 12000);
}

// Main ATM menu.
void SmartATM::run() {
    int choice;
    do {
        cout << "\n====================================\n";
        cout << "        SMART MULTI-BANK ATM\n";
        cout << "====================================\n";
        cout << "1. Customer Login\n";
        cout << "2. Process Pending Transfers\n";
        cout << "3. Sort Accounts by Balance\n";
        cout << "4. Show Recent Transactions\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        choice = readNumber();

        switch (choice) {
            case 1: {
                int index = login();
                if (index != -1) {
                    customerMenu(index);
                }
                break;
            }
            case 2:
                processPendingTransfers();
                break;
            case 3:
                sortAccounts();
                break;
            case 4:
                recentTransactions.display();
                break;
            case 5:
                cout << "Thank you for using Smart ATM.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 5);
}
