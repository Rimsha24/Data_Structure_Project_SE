# Smart Multi-Bank ATM (C++)

This is one C++ mini-project organized into separate files by responsibility and data-structure concept. It should be kept together as one project folder in the GitHub repository.

## Project structure

- `Main/main.cpp` — program entry point; creates the `SmartATM` object and starts the program.
- `LinkedList/` — transaction-history node used to build each account's linked list.
- `Queue/` — circular FIFO queue for pending money transfers.
- `Stack/` — LIFO stack for recent transaction records.
- `Sorting/` — bubble sort helper that orders account indexes by balance.
- `Account/` — account details and linked-list transaction history operations.
- `ATM/` — main ATM operations, menus, deposits, withdrawals, transfers, and PIN changes.
- `Models/` — small data structures used by the queue and stack.
- `Common/` — size constants and input validation function.

## Compile

Run this command from the `SmartATM_Project` folder:

```bash
g++ -std=c++11 Main/main.cpp Common/input_validation.cpp Queue/TransferQueue.cpp Stack/RecentStack.cpp LinkedList/Transaction.cpp Account/Account.cpp Sorting/AccountSorter.cpp ATM/SmartATM.cpp -o SmartATM
```

## Run

On Linux/macOS:

```bash
./SmartATM
```

On Windows with MinGW:

```bash
SmartATM.exe
```

All source and header files are required to compile the complete project. 
