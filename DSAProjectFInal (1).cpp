#include <iostream>
#include <string>
using namespace std;

#define MAX 5
#define SIZE 100

// MODULE 1: INVENTORY (1D ARRAY + SINGLY LINKED LIST)

class Inventory
{
    class Node
    {
    public:
        string company, category, model;
        int qty;
        float price;
        Node* next;

        Node(string c, string cat, string m, int q, float p)
        {
            company = c;
            category = cat;
            model = m;
            qty = q;
            price = p;
            next = NULL;
        }
    };

    string companies[3] = {"Toyota", "Honda", "Suzuki"};
    string categories[3] = {"Sedan", "SUV", "Hatchback"};
    Node* head;
    Node* tail;

public:
    Inventory()
    {
        head = NULL;
        tail = NULL;
    }

    void ShowOptions()
    {
        cout << "\nCompanies:\n";
        for(int i = 0; i < 3; i++)
            cout << i + 1 << ". " << companies[i] << "\n";

        cout << "\nCategories:\n";
        for(int i = 0; i < 3; i++)
            cout << i + 1 << ". " << categories[i] << "\n";
    }

    int AddCar(int c, int cat, string m, int q, float p)
    {
        if(c < 1 || c > 3 || cat < 1 || cat > 3 || q <= 0 || p <= 0)
            return 0;

        Node* temp = head;
        while(temp != NULL)
        {
            if(temp->company == companies[c-1] && temp->model == m)
            {
                cout << "Model already exists for this company.\n";
                return 0;
            }
            temp = temp->next;
        }

        Node* n = new Node(companies[c-1], categories[cat-1], m, q, p);

        if(head == NULL)
            head = tail = n;
        else
        {
            tail->next = n;
            tail = n;
        }
        return 1;
    }

    void Display()
    {
        if(head == NULL)
        {
            cout << "No cars available.\n";
            return;
        }

        cout << "\n========== CAR INVENTORY ==========\n";
        Node* temp = head;
        while(temp != NULL)
        {
            cout << "\nCompany: " << temp->company
                 << "\nCategory: " << temp->category
                 << "\nModel: " << temp->model
                 << "\nQuantity: " << temp->qty
                 << "\nPrice: " << temp->price << "\n";
            cout << "-----------------------------------\n";
            temp = temp->next;
        }
    }

    int Search(string company, string model)
    {
        Node* temp = head;
        while(temp != NULL)
        {
            if(temp->company == company && temp->model == model)
            {
                cout << "\nCompany: " << temp->company
                     << "\nCategory: " << temp->category
                     << "\nModel: " << temp->model
                     << "\nQuantity: " << temp->qty
                     << "\nPrice: " << temp->price << "\n";
                return 1;
            }
            temp = temp->next;
        }
        cout << "Car not found.\n";
        return 0;
    }

    int SellCar(string company, string model, int q)
    {
        Node* temp = head;
        while(temp != NULL)
        {
            if(temp->company == company && temp->model == model)
            {
                if(q <= 0 || temp->qty < q)
                {
                    cout << "Invalid quantity or insufficient stock.\n";
                    return 0;
                }

                temp->qty -= q;
                cout << "\nSale successful!\n";
                cout << "Company: " << temp->company
                     << "\nModel: " << temp->model
                     << "\nSold Quantity: " << q
                     << "\nRemaining Quantity: " << temp->qty
                     << "\nTotal Amount: " << temp->price * q << "\n";
                return 1;
            }
            temp = temp->next;
        }
        cout << "Car not found.\n";
        return 0;
    }
};

// MODULE 2: CUSTOMER (DOUBLY LINKED LIST)

class Customer
{
    class Node
    {
    public:
        int id;
        string name, phone, address;
        Node* next;
        Node* prev;

        Node(int i, string n, string p, string a)
        {
            id = i;
            name = n;
            phone = p;
            address = a;
            next = NULL;
            prev = NULL;
        }
    };

    Node* head;
    Node* tail;
    int nextID;

public:
    Customer()
    {
        head = NULL;
        tail = NULL;
        nextID = 1;
    }

    int AddCustomer(string n, string p, string a)
    {
        Node* newNode = new Node(nextID, n, p, a);

        if(head == NULL)
            head = tail = newNode;
        else
        {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        cout << "Customer added successfully.\n";
        cout << "Customer ID: " << nextID << "\n";
        return nextID++;
    }

    void Display()
    {
        if(head == NULL)
        {
            cout << "No customers found.\n";
            return;
        }

        cout << "\n========== CUSTOMER RECORDS ==========\n";
        Node* temp = head;
        while(temp != NULL)
        {
            cout << "\nID: " << temp->id
                 << "\nName: " << temp->name
                 << "\nPhone: " << temp->phone
                 << "\nAddress: " << temp->address << "\n";
            cout << "--------------------------------------\n";
            temp = temp->next;
        }
    }

    void Search(int id)
    {
        Node* temp = head;
        while(temp != NULL)
        {
            if(temp->id == id)
            {
                cout << "\nID: " << temp->id
                     << "\nName: " << temp->name
                     << "\nPhone: " << temp->phone
                     << "\nAddress: " << temp->address << "\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Customer not found.\n";
    }

    void DeleteCustomer(int id)
    {
        Node* temp = head;

        while(temp != NULL)
        {
            if(temp->id == id)
            {
                if(temp->prev != NULL)
                    temp->prev->next = temp->next;
                else
                    head = temp->next;

                if(temp->next != NULL)
                    temp->next->prev = temp->prev;
                else
                    tail = temp->prev;

                delete temp;
                cout << "Customer deleted successfully.\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Customer not found.\n";
    }
};

// MODULE 3: TEST DRIVE (NORMAL QUEUE + CIRCULAR QUEUE)

class TestDrive
{
    string waiting[MAX];
    int front, rear;

    string slots[MAX];
    int cfront, crear;

public:
    TestDrive()
    {
        front = 0;
        rear = -1;
        cfront = -1;
        crear = -1;
    }

    // Normal Queue: same front/rear method as the provided Queue file
    void AddWaiting(string name)
    {
        if(rear == MAX - 1)
        {
            cout << "Waiting queue is full.\n";
            return;
        }
        waiting[++rear] = name;
        cout << "Customer added to waiting queue.\n";
    }

    void ProcessWaiting()
    {
        if(front > rear)
        {
            cout << "Waiting queue is empty.\n";
            return;
        }

        cout << "Next customer: " << waiting[front] << "\n";
        front++;

        if(front > rear)
        {
            front = 0;
            rear = -1;
        }
    }

    void DisplayWaiting()
    {
        if(front > rear)
        {
            cout << "Waiting queue is empty.\n";
            return;
        }

        cout << "\n========== WAITING CUSTOMERS ==========\n";
        for(int i = front; i <= rear; i++)
            cout << "Customer: " << waiting[i] << "\n";
    }

    // Circular Queue for daily test drive slots
    void BookSlot(string name)
    {
        if((crear + 1) % MAX == cfront)
        {
            cout << "All daily slots are booked.\n";
            return;
        }

        if(cfront == -1)
            cfront = 0;

        crear = (crear + 1) % MAX;
        slots[crear] = name;
        cout << "Test drive slot booked successfully.\n";
    }

    void CompleteSlot()
    {
        if(cfront == -1)
        {
            cout << "No booked slots.\n";
            return;
        }

        cout << "Completed customer: " << slots[cfront] << "\n";

        if(cfront == crear)
        {
            cfront = -1;
            crear = -1;
        }
        else
            cfront = (cfront + 1) % MAX;
    }

    void DisplaySlots()
    {
        if(cfront == -1)
        {
            cout << "No booked slots.\n";
            return;
        }

        cout << "\n========== BOOKED TEST DRIVE SLOTS ==========\n";
        int i = cfront;
        int count = 1;

        while(i != crear)
        {
            count++;
            i = (i + 1) % MAX;
        }

        i = cfront;
        for(int j = 0; j < count; j++)
        {
            cout << "Customer: " << slots[i] << "\n";
            i = (i + 1) % MAX;
        }
    }
};

// MODULE 4: SERVICE (QUEUE USING LINKED LIST)

class Service
{
    class Node
    {
    public:
        string name, car;
        Node* next;

        Node(string n, string c)
        {
            name = n;
            car = c;
            next = NULL;
        }
    };

    Node* front;
    Node* rear;

public:
    Service()
    {
        front = NULL;
        rear = NULL;
    }

    void AddService(string name, string car)
    {
        Node* n = new Node(name, car);

        if(rear == NULL)
            front = rear = n;
        else
        {
            rear->next = n;
            rear = n;
        }
        cout << "Service request added successfully.\n";
    }

    void ProcessService()
    {
        if(front == NULL)
        {
            cout << "No pending services.\n";
            return;
        }

        Node* temp = front;
        cout << "\nService completed:\n";
        cout << "Customer: " << temp->name
             << "\nCar Model: " << temp->car << "\n";

        front = front->next;
        if(front == NULL)
            rear = NULL;

        delete temp;
    }

    void Display()
    {
        if(front == NULL)
        {
            cout << "No pending services.\n";
            return;
        }

        cout << "\n========== PENDING SERVICES ==========\n";
        Node* temp = front;
        while(temp != NULL)
        {
            cout << "\nCustomer: " << temp->name
                 << "\nCar Model: " << temp->car << "\n";
            cout << "--------------------------------------\n";
            temp = temp->next;
        }
    }
};

// MODULE 5: HISTORY (ARRAY STACK + LINKED LIST STACK)

class History
{
    string arr[SIZE];
    int top;

    class Node
    {
    public:
        int id;
        string name;
        Node* next;

        Node(int i, string n)
        {
            id = i;
            name = n;
            next = NULL;
        }
    };

    Node* linkTop;

public:
    History()
    {
        top = -1;
        linkTop = NULL;
    }

    // Array Stack: same top and array method as provided file
    void PushArray(string data)
    {
        if(top == SIZE - 1)
        {
            cout << "Sales history stack is full.\n";
            return;
        }
        top++;
        arr[top] = data;
    }

    void PopArray()
    {
        if(top == -1)
        {
            cout << "Array stack is empty.\n";
            return;
        }

        cout << "Removed: " << arr[top] << "\n";
        top--;
    }

    void DisplayArray()
    {
        if(top == -1)
        {
            cout << "No sales history.\n";
            return;
        }

        cout << "\n========== SALES HISTORY ==========\n";
        for(int i = top; i >= 0; i--)
            cout << arr[i] << "\n";
    }

    // Linked Stack: same push/pop logic as provided file
    void PushLinked(int id, string name)
    {
        Node* n = new Node(id, name);
        n->next = linkTop;
        linkTop = n;
    }

    void PopLinked()
    {
        if(linkTop == NULL)
        {
            cout << "Linked stack is empty.\n";
            return;
        }

        Node* temp = linkTop;
        cout << "Removed customer: " << temp->id << " | " << temp->name << "\n";
        linkTop = linkTop->next;
        delete temp;
    }

    void DisplayLinked()
    {
        if(linkTop == NULL)
        {
            cout << "No customer registration history.\n";
            return;
        }

        cout << "\n========== CUSTOMER HISTORY ==========\n";
        Node* temp = linkTop;
        while(temp != NULL)
        {
            cout << "Customer ID: " << temp->id << " | Name: " << temp->name << "\n";
            temp = temp->next;
        }
    }
};

// MAIN CLASS

class Main
{
    Inventory inv;
    Customer cust;
    TestDrive drive;
    Service service;
    History history;

    void InventoryMenu()
    {
        int ch, c, cat, q;
        float price;
        string model, company;

        do
        {
            cout << "\n--- INVENTORY MANAGEMENT ---\n";
            cout << "1. Add Car\n2. Display All Cars\n";
            cout << "3. Search Car\n4. Sell Car\n5. Back\n";
            cout << "Choice: ";
            cin >> ch;

            if(ch == 1)
            {
                inv.ShowOptions();
                cout << "Company number: ";
                cin >> c;
                cout << "Category number: ";
                cin >> cat;
                cout << "Model: ";
                getline(cin >> ws, model);
                cout << "Quantity: ";
                cin >> q;
                cout << "Price: ";
                cin >> price;

                if(inv.AddCar(c, cat, model, q, price))
                {
                    history.PushArray("Car added: " + model);
                    cout << "Car added successfully.\n";
                }
                else
                    cout << "Invalid input or duplicate model.\n";
            }
            else if(ch == 2)
                inv.Display();
            else if(ch == 3)
            {
                cout << "Company name: ";
                getline(cin >> ws, company);
                cout << "Model: ";
                getline(cin >> ws, model);
                inv.Search(company, model);
            }
            else if(ch == 4)
            {
                cout << "Company name: ";
                getline(cin >> ws, company);
                cout << "Model: ";
                getline(cin >> ws, model);
                cout << "Quantity to sell: ";
                cin >> q;

                if(inv.SellCar(company, model, q))
                    history.PushArray("Sold: " + company + " " + model);
            }
            else if(ch != 5)
                cout << "Invalid choice.\n";

        } while(ch != 5);
    }

    void CustomerMenu()
    {
        int ch, id;
        string name, phone, address;

        do
        {
            cout << "\n--- CUSTOMER MANAGEMENT ---\n";
            cout << "1. Add Customer\n2. Display Customers\n";
            cout << "3. Search Customer\n4. Delete Customer\n5. Back\n";
            cout << "Choice: ";
            cin >> ch;

            if(ch == 1)
            {
                cout << "Name: ";
                getline(cin >> ws, name);
                cout << "Phone: ";
                getline(cin >> ws, phone);
                cout << "Address: ";
                getline(cin >> ws, address);

                id = cust.AddCustomer(name, phone, address);
                history.PushLinked(id, name);
            }
            else if(ch == 2)
                cust.Display();
            else if(ch == 3)
            {
                cout << "Customer ID: ";
                cin >> id;
                cust.Search(id);
            }
            else if(ch == 4)
            {
                cout << "Customer ID: ";
                cin >> id;
                cust.DeleteCustomer(id);
            }
            else if(ch != 5)
                cout << "Invalid choice.\n";

        } while(ch != 5);
    }

    void TestDriveMenu()
    {
        int ch;
        string name;

        do
        {
            cout << "\n--- TEST DRIVE MANAGEMENT ---\n";
            cout << "1. Add Waiting Customer\n";
            cout << "2. Process Waiting Customer\n";
            cout << "3. Display Waiting Queue\n";
            cout << "4. Book Daily Slot\n";
            cout << "5. Complete Test Drive\n";
            cout << "6. Display Booked Slots\n";
            cout << "7. Back\n";
            cout << "Choice: ";
            cin >> ch;

            if(ch == 1)
            {
                cout << "Customer name: ";
                getline(cin >> ws, name);
                drive.AddWaiting(name);
            }
            else if(ch == 2)
                drive.ProcessWaiting();
            else if(ch == 3)
                drive.DisplayWaiting();
            else if(ch == 4)
            {
                cout << "Customer name: ";
                getline(cin >> ws, name);
                drive.BookSlot(name);
            }
            else if(ch == 5)
                drive.CompleteSlot();
            else if(ch == 6)
                drive.DisplaySlots();
            else if(ch != 7)
                cout << "Invalid choice.\n";

        } while(ch != 7);
    }

    void ServiceMenu()
    {
        int ch;
        string name, car;

        do
        {
            cout << "\n--- SERVICE MANAGEMENT ---\n";
            cout << "1. Add Service Request\n";
            cout << "2. Process Service\n";
            cout << "3. Display Pending Services\n";
            cout << "4. Back\n";
            cout << "Choice: ";
            cin >> ch;

            if(ch == 1)
            {
                cout << "Customer name: ";
                getline(cin >> ws, name);
                cout << "Car model: ";
                getline(cin >> ws, car);
                service.AddService(name, car);
            }
            else if(ch == 2)
                service.ProcessService();
            else if(ch == 3)
                service.Display();
            else if(ch != 4)
                cout << "Invalid choice.\n";

        } while(ch != 4);
    }

    void HistoryMenu()
    {
        int ch;

        do
        {
            cout << "\n--- OPERATION HISTORY ---\n";
            cout << "1. Display Sales History (Array Stack)\n";
            cout << "2. Pop Sales History\n";
            cout << "3. Display Customer History (Linked Stack)\n";
            cout << "4. Pop Customer History\n";
            cout << "5. Back\n";
            cout << "Choice: ";
            cin >> ch;

            if(ch == 1)
                history.DisplayArray();
            else if(ch == 2)
                history.PopArray();
            else if(ch == 3)
                history.DisplayLinked();
            else if(ch == 4)
                history.PopLinked();
            else if(ch != 5)
                cout << "Invalid choice.\n";

        } while(ch != 5);
    }

public:
    void Run()
    {
        int ch;

        do
        {
            cout << "\n====================================\n";
            cout << "    CAR SHOWROOM MANAGEMENT SYSTEM\n";
            cout << "====================================\n";
            cout << "1. Inventory Management\n";
            cout << "2. Customer Management\n";
            cout << "3. Test Drive Management\n";
            cout << "4. Service Management\n";
            cout << "5. Operation History\n";
            cout << "6. Exit\n";
            cout << "Enter choice: ";
            cin >> ch;

            if(ch == 1)
                InventoryMenu();
            else if(ch == 2)
                CustomerMenu();
            else if(ch == 3)
                TestDriveMenu();
            else if(ch == 4)
                ServiceMenu();
            else if(ch == 5)
                HistoryMenu();
            else if(ch == 6)
                cout << "Thank you!\n";
            else
                cout << "Invalid choice.\n";

        } while(ch != 6);
    }
};

int main()
{
    Main obj;
    obj.Run();
    return 0;
}
