#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

const int DELIVERY = 100;

// clears the console screen on Windows and Linux/Mac
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// waits for Enter so the user can read the output
void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(1000, '\n');
    cin.get();
}

// keeps asking until the user enters a valid integer
int readInt() {
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Enter a number: ";
    }
    return x;
}

// converts a string to lowercase for case-insensitive search
string toLower(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

// a single menu item
class Item {
public:
    int id;
    string name;
    int price;

    Item() {
        id = 0;
        name = "";
        price = 0;
    }

    Item(int i, string n, int p) {
        id = i;
        name = n;
        price = p;
    }
};

// a placed order
class Order {
public:
    int id;
    string name;
    int items;
    int bill;

    Order() {
        id = 0;
        name = "";
        items = 0;
        bill = 0;
    }
};

// fixed menu stored in an array
class Menu {
public:
    Item items[6];
    int size;

    Menu() {
        size = 6;
        items[0] = Item(1, "Burger", 450);
        items[1] = Item(2, "Biryani", 300);
        items[2] = Item(3, "Pizza", 900);
        items[3] = Item(4, "Karahi", 1200);
        items[4] = Item(5, "Fries", 150);
        items[5] = Item(6, "Drink", 80);
    }

    void show() {
        cout << "\n===== MENU =====\n";
        for (int i = 0; i < size; i++) {
            cout << items[i].id << ". " << items[i].name << " - Rs " << items[i].price << endl;
        }
    }

    // sorts the menu by price, lowest first
    void bubbleSort() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - 1 - i; j++) {
                if (items[j].price > items[j + 1].price) {
                    Item temp = items[j];
                    items[j] = items[j + 1];
                    items[j + 1] = temp;
                }
            }
        }
        cout << "Menu sorted by price.\n";
    }

    // finds items whose name contains the typed word
    void linearSearch() {
        string word;
        cout << "Item name: ";
        cin >> word;
        bool found = false;
        for (int i = 0; i < size; i++) {
            if (toLower(items[i].name).find(toLower(word)) != string::npos) {
                cout << "Found: " << items[i].id << ". " << items[i].name << " - Rs " << items[i].price << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "Item not found.\n";
        }
    }

    // returns the index of the item with this id, or -1
    int findItem(int id) {
        for (int i = 0; i < size; i++) {
            if (items[i].id == id) {
                return i;
            }
        }
        return -1;
    }
};

// one node of the cart's linked list
class CartNode {
public:
    Item item;
    CartNode* next;

    CartNode(Item it) {
        item = it;
        next = NULL;
    }
};

// cart is a singly linked list, undo uses a stack
class Cart {
private:
    CartNode* head;
    int undoStack[100];
    int top;

public:
    Cart() {
        head = NULL;
        top = -1;
    }

    bool isEmpty() {
        return head == NULL;
    }

    // adds an item at the end of the list and pushes its id on the stack
    void add(Item it) {
        if (top == 99) {
            cout << "Cart is full.\n";
            return;
        }

        CartNode* node = new CartNode(it);
        if (head == NULL) {
            head = node;
        } else {
            CartNode* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = node;
        }

        top++;
        undoStack[top] = it.id;
        cout << it.name << " added.\n";
    }

    // pops the last id and removes that item from the list
    void undo() {
        if (top == -1) {
            cout << "Nothing to undo.\n";
            return;
        }

        int id = undoStack[top];
        top--;

        CartNode* temp = head;
        CartNode* before = NULL;
        while (temp->item.id != id) {
            before = temp;
            temp = temp->next;
        }

        if (before == NULL) {
            head = temp->next;
        } else {
            before->next = temp->next;
        }
        cout << temp->item.name << " removed.\n";
        delete temp;
    }

    int total() {
        int sum = 0;
        for (CartNode* t = head; t != NULL; t = t->next) {
            sum += t->item.price;
        }
        return sum;
    }

    int count() {
        int c = 0;
        for (CartNode* t = head; t != NULL; t = t->next) {
            c++;
        }
        return c;
    }

    void show() {
        if (head == NULL) {
            cout << "Cart is empty.\n";
            return;
        }
        cout << "\n--- Cart ---\n";
        for (CartNode* t = head; t != NULL; t = t->next) {
            cout << t->item.name << " - Rs " << t->item.price << endl;
        }
        cout << "Subtotal: Rs " << total() << endl;
    }

    // frees all nodes after an order is placed
    void clear() {
        while (head != NULL) {
            CartNode* temp = head;
            head = head->next;
            delete temp;
        }
        top = -1;
    }
};

// simple array queue, first order in is the first served
class OrderQueue {
private:
    Order orders[50];
    int front;
    int rear;

public:
    OrderQueue() {
        front = 0;
        rear = -1;
    }

    int count() {
        return rear - front + 1;
    }

    bool isFull() {
        return rear == 49;
    }

    void enqueue(Order o) {
        rear++;
        orders[rear] = o;
    }

    Order dequeue() {
        Order o = orders[front];
        front++;
        return o;
    }
};

// one node of the history's doubly linked list
class HistoryNode {
public:
    Order order;
    HistoryNode* prev;
    HistoryNode* next;

    HistoryNode(Order o) {
        order = o;
        prev = NULL;
        next = NULL;
    }
};

// served orders are stored in a doubly linked list
class History {
private:
    HistoryNode* head;
    HistoryNode* tail;

public:
    History() {
        head = NULL;
        tail = NULL;
    }

    // adds a served order at the tail
    void add(Order o) {
        HistoryNode* node = new HistoryNode(o);
        node->prev = tail;
        if (tail == NULL) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
    }

    // prints history forward or backward based on the user's choice
    void show() {
        if (head == NULL) {
            cout << "No history.\n";
            return;
        }
        cout << "1. Oldest -> Newest   2. Newest -> Oldest: ";
        int choice = readInt();

        HistoryNode* t = (choice == 1) ? head : tail;
        while (t != NULL) {
            cout << "Order #" << t->order.id << " | " << t->order.name << " | Items: " << t->order.items << " | Rs " << t->order.bill << endl;
            t = (choice == 1) ? t->next : t->prev;
        }
    }
};

// turns the cart into an order and adds it to the queue
void placeOrder(Cart& cart, OrderQueue& orders, int& nextId) {
    if (cart.isEmpty()) {
        cout << "Please add items to the cart first!\n";
        return;
    }
    if (orders.isFull()) {
        cout << "Queue is full.\n";
        return;
    }

    Order o;
    cout << "Your name: ";
    cin >> o.name;
    o.id = nextId;
    nextId++;
    o.items = cart.count();
    o.bill = cart.total() + DELIVERY;

    cart.show();
    cout << "Delivery: Rs " << DELIVERY << endl;
    cout << "TOTAL BILL: Rs " << o.bill << endl;

    int ahead = orders.count();
    orders.enqueue(o);
    cart.clear();

    cout << "Order #" << o.id << " placed!\n";
    cout << "There are " << ahead << " orders ahead of you. Estimated time: " << (ahead * 5 + 20) << " min.\n";
}

// removes the oldest order from the queue and saves it in history
void serveOrder(OrderQueue& orders, History& history) {
    if (orders.count() == 0) {
        cout << "No orders in the queue.\n";
        return;
    }
    Order o = orders.dequeue();
    history.add(o);
    cout << "Order #" << o.id << " (" << o.name << ") delivered.\n";
}

int main() {
    Menu menu;
    Cart cart;
    OrderQueue orders;
    History history;
    int nextId = 1;
    int choice;

    // main loop runs until the user chooses 0
    do {
        clearScreen();
        menu.show();
        cout << "\n1.Add item  2.Undo  3.Cart  4.Sort  5.Search  6.Place order  7.Serve order  8.History  0.Exit\n";
        cout << "Choice: ";
        choice = readInt();

        switch (choice) {
            case 1: {
                cout << "Item ID: ";
                int index = menu.findItem(readInt());
                if (index == -1) {
                    cout << "Invalid ID!\n";
                } else {
                    cart.add(menu.items[index]);
                }
                break;
            }
            case 2: cart.undo(); break;
            case 3: cart.show(); break;
            case 4: menu.bubbleSort(); break;
            case 5: menu.linearSearch(); break;
            case 6: placeOrder(cart, orders, nextId); break;
            case 7: serveOrder(orders, history); break;
            case 8: history.show(); break;
        }

        if (choice != 0) {
            pause();
        }
    } while (choice != 0);

    cout << "Thank you! (Press Enter)";
    cin.ignore(1000, '\n');
    cin.get();
    return 0;
}
