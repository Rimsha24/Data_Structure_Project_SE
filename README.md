# Food Ordering System (C++)

A console-based food ordering system built in C++ to practice core Data Structures and Algorithms. Customers can browse a menu, build a cart, undo mistakes, place orders, and the restaurant can serve orders in the sequence they arrived.

## Features

- View the menu with item IDs and prices
- Add items to the cart by ID
- Undo the last added item
- View the cart with subtotal
- Sort the menu by price
- Search the menu by item name (partial, case-insensitive)
- Place an order with a delivery charge and an estimated waiting time
- Serve orders in first-come, first-served order
- View order history from oldest to newest or newest to oldest
- Screen clears after every action so only the current menu is shown
- Input validation: non-numeric input is rejected and asked again

## Menu

| ID | Item    | Price (Rs) |
|----|---------|-----------|
| 1  | Burger  | 450       |
| 2  | Biryani | 300       |
| 3  | Pizza   | 900       |
| 4  | Karahi  | 1200      |
| 5  | Fries   | 150       |
| 6  | Drink   | 80        |

A flat delivery charge of Rs 100 is added to every order.

## Data Structures and Algorithms Used

| Concept             | Where it is used                      | Purpose                                |
|---------------------|---------------------------------------|----------------------------------------|
| Array               | Menu, order queue, undo stack storage | Fixed-size storage                     |
| Singly Linked List  | Cart                                  | Dynamic list of selected items         |
| Stack (LIFO)        | Undo feature                          | Remove the most recently added item    |
| Queue (FIFO)        | Order processing                      | Serve orders in arrival order          |
| Doubly Linked List  | Order history                         | Browse history in both directions      |
| Bubble Sort         | Sort menu                             | Order items by price                   |
| Linear Search       | Search menu, find item by ID          | Locate items                           |

## Requirements

- A C++ compiler such as g++ (MinGW on Windows, or g++/clang on Linux and macOS)
- C++11 or later

## Build and Run

```bash
g++ food_order.cpp -o food_order
./food_order
```

On Windows:

```bash
g++ food_order.cpp -o food_order.exe
food_order.exe
```

## How to Use

When the program starts, the menu and the options list appear:

```
1.Add item  2.Undo  3.Cart  4.Sort  5.Search  6.Place order  7.Serve order  8.History  0.Exit
```

| Option | Action |
|--------|--------|
| 1 | Enter an item ID to add it to the cart |
| 2 | Remove the last item you added |
| 3 | Show the cart and subtotal |
| 4 | Sort the menu by price (lowest first) |
| 5 | Search the menu by name, for example `bur` finds Burger |
| 6 | Enter your name to place the order; the bill includes delivery |
| 7 | Serve the oldest pending order and move it to history |
| 8 | View history, choosing oldest-to-newest or newest-to-oldest |
| 0 | Exit the program |

After each action, press Enter to continue.

### Example Flow

1. Choose `1`, enter `1` to add a Burger.
2. Choose `1`, enter `5` to add Fries.
3. Choose `3` to see the cart: Rs 600.
4. Choose `6`, enter your name. Bill: Rs 600 + Rs 100 delivery = Rs 700.
5. Choose `7` to serve the order.
6. Choose `8` to see it in the history.

## Waiting Time Estimate

When an order is placed, the estimate is calculated as:

```
(orders ahead of you x 5) + 20 minutes
```

## Project Structure

```
food_order.cpp   Complete source code (single file)
README.md        Project documentation
```

Main classes: `Item`, `Order`, `Menu`, `CartNode`, `Cart`, `OrderQueue`, `HistoryNode`, `History`.

## Known Limitations

- The order queue is a linear array of 50 slots. Freed slots are not reused, so at most 50 orders can be placed in one run. A circular queue would remove this limit.
- If the same item is in the cart twice, undo removes the first matching item, not necessarily the last one added.
- Sorting changes the menu order permanently for the rest of the run.
- Data is not saved to a file. Everything resets when the program exits.
- The customer name must be a single word, because input is read with `cin >>`.

## Possible Improvements

- Use a circular queue for orders
- Keep a tail pointer in the cart so adding an item is O(1)
- Save order history to a file
- Add item quantities instead of adding the same item repeatedly
- Add binary search after sorting
