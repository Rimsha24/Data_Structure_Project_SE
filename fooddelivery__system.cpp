#include <iostream>
#include <string>

using namespace std;
class Menu {
private:
    string items[8] = { "Zinger Burger","beef burger ","shawarma", "Chicken Biryani","chicken tikka pizza", "Pepperoni Pizza","momos", "Loaded Fries"};
    double prices[8] = { 300,350,200,350,1100,1100,500,600};

public:
    void showMenu() {
        cout << "\n--- RESTAURANT MENU (Array) ---\n";
        for (int i = 0; i < 8; i++) {
            cout << (i + 1) << ". " << items[i] << " - " << prices[i] << "\n";
        }
        cout << "-------------------------------\n";
    }

    string getItemName(int choice) {
        return items[choice - 1];
    }

    double getItemPrice(int choice) {
        return prices[choice - 1];
    }
};


class Node {
public:
    int orderId;
    string customerName;
    string itemName;
    int quantity;
    double totalBill;
    string status;
    Node* next;

    Node(int id, string name, string item, int qty, double bill, string st) {
        orderId = id;
        customerName = name;
        itemName = item;
        quantity = qty;
        totalBill = bill;
        status = st;
        next = nullptr;
    }
};

class AllOrdersList {
private:
    Node* head;

public:
    AllOrdersList() {
        head = nullptr;
    }

    void addOrder(int id, string cust, string item, int qty, double bill) {
        Node* newNode = new Node(id, cust, item, qty, bill, "Pending");
        if (head == nullptr) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    void updateStatus(int id, string newStatus) {
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->orderId == id) {
                temp->status = newStatus;
                return;
            }
            temp = temp->next;
        }
    }

    void showAllOrders() {
        if (head == nullptr) {
            cout << "\n[Info] No orders placed yet.\n";
            return;
        }
        cout << "\n--- ALL ORDERS HISTORY (Linked List) ---\n";
        Node* temp = head;
        while (temp != nullptr) {
            cout << "Order #" << temp->orderId << " | " << temp->customerName
                << " | " << temp->itemName << " (x" << temp->quantity << ")"
                << " | " << temp->totalBill << " | Status: " << temp->status << "\n";
            temp = temp->next;
        }
    }
};

class PendingQueue {
private:
    Node* front;
    Node* rear;

public:
    PendingQueue() {
        front = nullptr;
        rear = nullptr;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    void enqueue(int id, string cust, string item, int qty, double bill) {
        Node* newNode = new Node(id, cust, item, qty, bill, "Pending");
        if (rear == nullptr) {
            front = rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    
    Node* dequeue() {
        if (isEmpty()) {
            return nullptr;
        }
        Node* temp = front;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        temp->next = nullptr;
        return temp;
    }

    Node* removeOrder(int id) {
        if (isEmpty()) {
            return nullptr;
        }
        Node* curr = front;
        Node* prev = nullptr;

        while (curr != nullptr) {
            if (curr->orderId == id) {
                if (curr == front) {
                    front = front->next;
                    if (front == nullptr) rear = nullptr;
                }
                else {
                    prev->next = curr->next;
                    if (curr == rear) rear = prev;
                }
                curr->next = nullptr;
                return curr;
            }
            prev = curr;
            curr = curr->next;
        }
        return nullptr;
    }

    void showPending() {
        if (isEmpty()) {
            cout << "\n[Info] No pending orders in queue.\n";
            return;
        }
        cout << "\n--- PENDING ORDERS (Queue) ---\n";
        Node* temp = front;
        while (temp != nullptr) {
            cout << "Order #" << temp->orderId << " | " << temp->customerName
                << " | " << temp->itemName << " (x" << temp->quantity << ")\n";
            temp = temp->next;
        }
    }
};


class CancelledStack {
private:
    Node* top;

public:
    CancelledStack() {
        top = nullptr;
    }

    void push(Node* cancelledNode) {
        if (cancelledNode == nullptr) return;
        cancelledNode->status = "Cancelled";
        cancelledNode->next = top;
        top = cancelledNode;
    }

    void showCancelled() {
        if (top == nullptr) {
            cout << "\n[Info] No cancelled orders.\n";
            return;
        }
        cout << "\n--- CANCELLED ORDERS (Stack - Latest First) ---\n";
        Node* temp = top;
        while (temp != nullptr) {
            cout << "Order #" << temp->orderId << " | " << temp->customerName
                << " | " << temp->itemName << " (x" << temp->quantity << ")"
                << " | Refund: " << temp->totalBill << "\n";
            temp = temp->next;
        }
    }
};


int main() {
    Menu menu;
    AllOrdersList allOrders;
    PendingQueue pendingQueue;
    CancelledStack cancelledStack;

    int choice;
    int nextOrderId = 101;

    while (true) {
        cout << "\n=== FOOD DELIVERY SYSTEM ===\n";
        cout << "1. View Menu (Array)\n";
        cout << "2. Place New Order\n";
        cout << "3. View Pending Orders (Queue)\n";
        cout << "4. Dispatch Next Order\n";
        cout << "5. Cancel Pending Order\n";
        cout << "6. View Cancelled Orders (Stack)\n";
        cout << "7. View All Orders (Linked List)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Exiting program...\n";
            break;
        }
        else if (choice == 1) {
            menu.showMenu();
        }
        else if (choice == 2) {
            menu.showMenu();
            int foodId, qty;
            string name;

            cout << "Select Food ID (1-7): ";
            cin >> foodId;

            if (foodId < 1 || foodId > 7) {
                cout << "[Error] Invalid Food ID!\n";
                continue;
            }

            cout << "Enter Quantity: ";
            cin >> qty;
            cout << "Enter Customer First Name: ";
            cin >> name;

            string foodName = menu.getItemName(foodId);
            double total = menu.getItemPrice(foodId) * qty;

            allOrders.addOrder(nextOrderId, name, foodName, qty, total);
            pendingQueue.enqueue(nextOrderId, name, foodName, qty, total);

            cout << "\n[Success] Order #" << nextOrderId << " placed for " << name << "!\n";
            nextOrderId++;
        }
        else if (choice == 3) {
            pendingQueue.showPending();
        }
        else if (choice == 4) {
            Node* dispatched = pendingQueue.dequeue();
            if (dispatched == nullptr) {
                cout << "\n[Info] No pending orders to dispatch.\n";
            }
            else {
                allOrders.updateStatus(dispatched->orderId, "Delivered");
                cout << "\n[Dispatched] Order #" << dispatched->orderId << " delivered!\n";
                delete dispatched;
            }
        }
        else if (choice == 5) {
            if (pendingQueue.isEmpty()) {
                cout << "\n[Info] No pending orders to cancel.\n";
                continue;
            }
            pendingQueue.showPending();
            int cancelId;
            cout << "Enter Order ID to cancel: ";
            cin >> cancelId;

            Node* cancelled = pendingQueue.removeOrder(cancelId);
            if (cancelled == nullptr) {
                cout << "\n[Error] Order ID not found in pending queue.\n";
            }
            else {
                allOrders.updateStatus(cancelId, "Cancelled");
                cancelledStack.push(cancelled);
                cout << "\n[Cancelled] Order #" << cancelId << " moved to Cancelled Stack.\n";
            }
        }
        else if (choice == 6) {
            cancelledStack.showCancelled();
        }
        else if (choice == 7) {
            allOrders.showAllOrders();
        }
        else {
            cout << "[Error] Invalid choice. Try again.\n";
        }
    }

    return 0;
}
