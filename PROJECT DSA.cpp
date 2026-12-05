#include <iostream>
#include <string>
using namespace std;

#define MAX 50

class MenuItem {
public:
    int id;
    string name;
    float price;
};

class OrderNode {
public:
    int orderID;
    string itemName;
    int quantity;
    float total;
    OrderNode* next;
};

class Cafe {
private:
    MenuItem menu[MAX];
    int menuCount;

    OrderNode* head;

    string waitingQueue[MAX];
    int front, rear, count;

    int orderStack[MAX];
    int top;

    int cafeGraph[4][4];

    string locations[4] = {
        "Kitchen",
        "Counter",
        "Dining",
        "Storage"
    };

public:

    void displayMenu() {
        cout << "\n------ CAFE MENU ------\n";

        for (int i = 0; i < menuCount; i++) {
            cout << "ID: " << menu[i].id
                 << " | Name: " << menu[i].name
                 << " | Price: Rs. " << menu[i].price << endl;
        }
    }

    void searchItem() {
        int id;

        cout << "Enter Item ID: ";
        cin >> id;

        for (int i = 0; i < menuCount; i++) {
            if (menu[i].id == id) {
                cout << "Item Found!\n";
                cout << "Name: " << menu[i].name << endl;
                cout << "Price: Rs. " << menu[i].price << endl;
                return;
            }
        }

        cout << "Item not found!\n";
    }

    void sortMenu() {
        for (int i = 0; i < menuCount - 1; i++) {
            for (int j = 0; j < menuCount - i - 1; j++) {

                if (menu[j].price > menu[j + 1].price) {
                    MenuItem temp = menu[j];
                    menu[j] = menu[j + 1];
                    menu[j + 1] = temp;
                }
            }
        }

        cout << "Menu sorted by price!\n";
        displayMenu();
    }

    void pushStack(int id) {
        if (top == MAX - 1) {
            cout << "Stack is full!\n";
            return;
        }

        top++;
        orderStack[top] = id;
    }

    void viewLastOrder() {
        if (top == -1) {
            cout << "No orders available!\n";
            return;
        }

        cout << "Last Order ID: " << orderStack[top] << endl;
    }

    void addOrder(int id, string name, int quantity, float total) {
        OrderNode* newOrder = new OrderNode;

        newOrder->orderID = id;
        newOrder->itemName = name;
        newOrder->quantity = quantity;
        newOrder->total = total;
        newOrder->next = NULL;

        if (head == NULL) {
            head = newOrder;
        }
        else {
            OrderNode* temp = head;

            while (temp->next != NULL) {
                temp = temp->next;
            }

            temp->next = newOrder;
        }
    }

    void placeOrder() {
        int id, quantity;
        string name = "";
        float total = 0;

        displayMenu();

        cout << "\nEnter Item ID: ";
        cin >> id;

        cout << "Enter Quantity: ";
        cin >> quantity;

        if (quantity <= 0) {
            cout << "Invalid quantity!\n";
            return;
        }

        for (int i = 0; i < menuCount; i++) {
            if (menu[i].id == id) {
                name = menu[i].name;
                total = menu[i].price * quantity;
                break;
            }
        }

        if (name == "") {
            cout << "Invalid Item ID!\n";
            return;
        }

        static int nextID = 1;
        int orderID = nextID++;

        cout << "\n------ BILL ------\n";
        cout << "Order ID: " << orderID << endl;
        cout << "Item: " << name << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Total: Rs. " << total << endl;

        addOrder(orderID, name, quantity, total);
        pushStack(orderID);

        cout << "Order placed successfully!\n";
    }

    void displayOrders() {
        if (head == NULL) {
            cout << "No order history!\n";
            return;
        }

        OrderNode* temp = head;

        cout << "\n------ ORDER HISTORY ------\n";

        while (temp != NULL) {
            cout << "Order ID: " << temp->orderID << endl;
            cout << "Item: " << temp->itemName << endl;
            cout << "Quantity: " << temp->quantity << endl;
            cout << "Total: Rs. " << temp->total << endl;
            cout << "--------------------\n";

            temp = temp->next;
        }
    }

    void addCustomer() {
        if (count == MAX) {
            cout << "Waiting list is full!\n";
            return;
        }

        string name;

        cout << "Enter Customer Name: ";
        cin >> name;

        rear = (rear + 1) % MAX;
        waitingQueue[rear] = name;

        count++;

        cout << "Customer added!\n";
    }

    void serveCustomer() {
        if (count == 0) {
            cout << "No customers waiting!\n";
            return;
        }

        cout << "Serving: " << waitingQueue[front] << endl;

        front = (front + 1) % MAX;
        count--;
    }

    void displayGraph() {
        cout << "\n------ CAFE CONNECTION GRAPH ------\n";

        for (int i = 0; i < 4; i++) {

            cout << locations[i] << " is connected to: ";

            for (int j = 0; j < 4; j++) {

                if (cafeGraph[i][j] == 1) {
                    cout << locations[j] << " ";
                }
            }

            cout << endl;
        }
    }

    Cafe() {
        menuCount = 0;
        head = NULL;

        front = 0;
        rear = -1;
        count = 0;

        top = -1;

        menu[0] = {1, "Burger", 450};
        menu[1] = {2, "Pizza", 1200};
        menu[2] = {3, "Sandwich", 300};
        menu[3] = {4, "Coffee", 200};
        menu[4] = {5, "Tea", 100};

        menuCount = 5;

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                cafeGraph[i][j] = 0;
            }
        }

        cafeGraph[0][1] = 1;
        cafeGraph[1][0] = 1;

        cafeGraph[1][2] = 1;
        cafeGraph[2][1] = 1;

        cafeGraph[0][3] = 1;
        cafeGraph[3][0] = 1;
    }

    void run() {
        int choice;

        do {
            cout << "\n===== CAFE MANAGEMENT =====\n";
            cout << "1. Display Menu\n";
            cout << "2. Search Item\n";
            cout << "3. Sort Menu\n";
            cout << "4. Place Order\n";
            cout << "5. View Order History\n";
            cout << "6. Add Customer\n";
            cout << "7. Serve Customer\n";
            cout << "8. View Last Order\n";
            cout << "9. Display Cafe Graph\n";
            cout << "10. Exit\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice) {

                case 1:
                    displayMenu();
                    break;

                case 2:
                    searchItem();
                    break;

                case 3:
                    sortMenu();
                    break;

                case 4:
                    placeOrder();
                    break;

                case 5:
                    displayOrders();
                    break;
                case 6:
                    viewLastOrder();
                    break;

                case 7:
                    addCustomer();
                    break;

                case 8:
                    serveCustomer();
                    break;

                case 9:
                    viewLastOrder();
                    break;

                case 10:
                    displayGraph();
                    break;

                case 11:
                    cout << "Thank you!\n";
                    break;

                default:
                    cout << "Invalid choice!\n";
            }

        } while (choice != 11);
    }
};

int main() {
    Cafe c;

    c.run();

    return 0;
}
