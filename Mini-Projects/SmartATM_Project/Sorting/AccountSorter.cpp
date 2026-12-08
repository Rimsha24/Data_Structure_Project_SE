#include "AccountSorter.h"

#include <vector>

using namespace std;

// Bubble sort is used to order indexes without changing the original accounts.
vector<int> sortAccountIndicesByBalance(const Account accounts[], int accountCount) {
    vector<int> order(accountCount);

    for (int i = 0; i < accountCount; i++) {
        order[i] = i;
    }

    for (int i = 0; i < accountCount - 1; i++) {
        for (int j = 0; j < accountCount - i - 1; j++) {
            if (accounts[order[j]].balance < accounts[order[j + 1]].balance) {
                int temp = order[j];
                order[j] = order[j + 1];
                order[j + 1] = temp;
            }
        }
    }

    return order;
}
