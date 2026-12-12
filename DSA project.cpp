
#include <iostream>
#include <string>
using namespace std;

// ================= PATIENT CLASS =================

class Patient
{
public:
    int id;
    string name;
    int age;
    string disease;
    string priority;

    // Initializes the default values of a patient
    Patient()
    {
        id = 0;
        age = 0;
        priority = "Normal";
    }
};

// ================= LINKED LIST =================

class Node
{
public:
    Patient data;
    Node* next;

    // Creates a new node and stores patient data
    Node(Patient p)
    {
        data = p;
        next = NULL;
    }
};

class LinkedList
{
private:
    Node* head;

public:

    // Initializes an empty linked list
    LinkedList()
    {
        head = NULL;
    }

    // Adds a new patient at the end of the linked list
    void insertPatient(Patient p)
    {
        Node* newNode = new Node(p);

        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            Node* temp = head;

            while (temp->next != NULL)
            {
                temp = temp->next;
            }

            temp->next = newNode;
        }

        cout << "\nPatient Registered Successfully!\n";
    }

    // Displays all patient records stored in the linked list
    void displayPatients()
    {
        if (head == NULL)
        {
            cout << "\nNo Patient Records Found!\n";
            return;
        }

        Node* temp = head;

        cout << "\n========== PATIENT RECORDS ==========\n";

        while (temp != NULL)
        {
            cout << "\nPatient ID: " << temp->data.id;
            cout << "\nName: " << temp->data.name;
            cout << "\nAge: " << temp->data.age;
            cout << "\nDisease: " << temp->data.disease;
            cout << "\nPriority: " << temp->data.priority;
            cout << "\n-------------------------------------\n";

            temp = temp->next;
        }
    }

    // Searches for a patient using patient ID
    bool searchPatient(int id)
    {
        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->data.id == id)
            {
                cout << "\nPatient Found!\n";
                cout << "ID: " << temp->data.id << endl;
                cout << "Name: " << temp->data.name << endl;
                cout << "Age: " << temp->data.age << endl;
                cout << "Disease: " << temp->data.disease << endl;
                cout << "Priority: " << temp->data.priority << endl;

                return true;
            }

            temp = temp->next;
        }

        cout << "\nPatient Not Found!\n";
        return false;
    }

    // Deletes a patient record from the linked list
    bool deletePatient(int id)
    {
        if (head == NULL)
        {
            return false;
        }

        if (head->data.id == id)
        {
            Node* temp = head;
            head = head->next;
            delete temp;

            return true;
        }

        Node* temp = head;

        while (temp->next != NULL)
        {
            if (temp->next->data.id == id)
            {
                Node* del = temp->next;
                temp->next = del->next;

                delete del;
                return true;
            }

            temp = temp->next;
        }

        return false;
    }

    // Changes the priority of a patient
    bool updatePriority(int id)
    {
        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->data.id == id)
            {
                int choice;

                cout << "\n1. Normal Priority";
                cout << "\n2. Emergency Priority";
                cout << "\nEnter Priority: ";
                cin >> choice;

                if (choice == 1)
                {
                    temp->data.priority = "Normal";
                }
                else if (choice == 2)
                {
                    temp->data.priority = "Emergency";
                }
                else
                {
                    cout << "\nInvalid Choice!\n";
                    return false;
                }

                cout << "\nPriority Updated Successfully!\n";
                return true;
            }

            temp = temp->next;
        }

        cout << "\nPatient Not Found!\n";
        return false;
    }

    // Checks whether a patient ID already exists
    bool patientExists(int id)
    {
        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->data.id == id)
            {
                return true;
            }

            temp = temp->next;
        }

        return false;
    }
};

// ================= STACK =================

class StackNode
{
public:
    int id;
    StackNode* next;

    // Creates a new stack node
    StackNode(int value)
    {
        id = value;
        next = NULL;
    }
};

class Stack
{
private:
    StackNode* top;

public:

    // Initializes an empty stack
    Stack()
    {
        top = NULL;
    }

    // Pushes a new patient ID onto the stack
    void push(int id)
    {
        StackNode* newNode = new StackNode(id);

        newNode->next = top;
        top = newNode;
    }

    // Removes and returns the most recent patient ID
    int pop()
    {
        if (top == NULL)
        {
            return -1;
        }

        StackNode* temp = top;
        int id = temp->id;

        top = top->next;
        delete temp;

        return id;
    }

    // Displays recent patient registrations
    void displayStack()
    {
        if (top == NULL)
        {
            cout << "\nNo Recent Registrations!\n";
            return;
        }

        StackNode* temp = top;

        cout << "\nRecent Registrations (Latest First):\n";

        while (temp != NULL)
        {
            cout << "Patient ID: " << temp->id << endl;
            temp = temp->next;
        }
    }
};

// ================= QUEUE =================

class QueueNode
{
public:
    int id;
    QueueNode* next;

    // Creates a new queue node
    QueueNode(int value)
    {
        id = value;
        next = NULL;
    }
};

class Queue
{
private:
    QueueNode* front;
    QueueNode* rear;

public:

    // Initializes an empty queue
    Queue()
    {
        front = NULL;
        rear = NULL;
    }

    // Adds a patient ID at the rear of the queue
    void enqueue(int id)
    {
        QueueNode* newNode = new QueueNode(id);

        if (rear == NULL)
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
    }

    // Removes and returns the patient ID from the front
    int dequeue()
    {
        if (front == NULL)
        {
            return -1;
        }

        QueueNode* temp = front;
        int id = temp->id;

        front = front->next;

        if (front == NULL)
        {
            rear = NULL;
        }

        delete temp;

        return id;
    }

    // Displays all patient IDs in the waiting queue
void displayQueue()
{
    if (front == NULL)
    {
        cout << "\nWaiting List is Empty!\n";
        return;
    }

    QueueNode* temp = front;

    cout << "\n========== WAITING LIST ==========\n";

    while (temp != NULL)
    {
        cout << "Patient ID: " << temp->id << endl;

        temp = temp->next;
    }
}
};

// ================= MAIN FUNCTION =================

int main()
{
    LinkedList patients;
    Stack recent;
    Queue waiting;

    int choice;
    int id;
       
do
{
    cout << "\n========================================\n";
    cout << "       HOSPITAL MANAGEMENT SYSTEM\n";
    cout << "========================================\n";

    cout << "\n1. Register New Patient";
    cout << "\n2. Display All Patients";
    cout << "\n3. Search Patient by ID";
    cout << "\n4. Manage Patient Priority";
    cout << "\n5. View Patient Waiting List ";
    cout << "\n6. Call Next Patient ";
    cout << "\n7. View Recent Registrations ";
    cout << "\n8. Undo Recent Registration ";
    cout << "\n9. Discharge Patient";
    cout << "\n10. Exit System";

    cout << "\n\n========================================";
    cout << "\nEnter Your Choice: ";
    cin >> choice;

    // Register a new patient
    if (choice == 1)
    {
        Patient p;

        cout << "\nEnter Patient ID: ";
        cin >> p.id;

        if (patients.patientExists(p.id))
        {
            cout << "\nThis Patient ID Already Exists!\n";
        }
        else
        {
            cout << "Enter Patient Name: ";
            cin >> p.name;

            cout << "Enter Patient Age: ";
            cin >> p.age;

            cout << "Enter Disease: ";
            cin >> p.disease;

            p.priority = "Normal";

            patients.insertPatient(p);

            recent.push(p.id);
            waiting.enqueue(p.id);
        }
    }

    // Display all patients
    else if (choice == 2)
    {
        patients.displayPatients();
    }

    // Search patient by ID
    else if (choice == 3)
    {
        cout << "\nEnter Patient ID to Search: ";
        cin >> id;

        patients.searchPatient(id);
    }

    // Manage patient priority
    else if (choice == 4)
    {
        cout << "\nEnter Patient ID: ";
        cin >> id;

        patients.updatePriority(id);
    }

    // Display waiting list
    else if (choice == 5)
    {
        waiting.displayQueue();
    }

    // Call next patient from queue
    else if (choice == 6)
    {
        int nextID = waiting.dequeue();

        if (nextID == -1)
        {
            cout << "\nNo Patient in Waiting List!\n";
        }
        else if (patients.patientExists(nextID))
        {
            cout << "\nNow Calling Patient!\n";
            patients.searchPatient(nextID);
        }
        else
        {
            cout << "\nPatient Record Not Found!\n";
        }
    }

    // Display recent registrations
    else if (choice == 7)
    {
        recent.displayStack();
    }

    // Undo recent registration
    else if (choice == 8)
    {
        int undoID = recent.pop();

        if (undoID == -1)
        {
            cout << "\nNo Registration Available to Undo!\n";
        }
        else if (patients.deletePatient(undoID))
        {
            cout << "\nRecent Registration Undo Successfully!\n";
            cout << "Removed Patient ID: " << undoID << endl;
        }
        else
        {
            cout << "\nThis Patient Was Already Discharged.\n";
        }
    }

    // Discharge patient
    else if (choice == 9)
    {
        cout << "\nEnter Patient ID to Discharge: ";
        cin >> id;

        if (patients.deletePatient(id))
        {
            cout << "\nPatient Discharged Successfully!\n";
        }
        else
        {
            cout << "\nPatient Not Found!\n";
        }
    }

    // Exit the program
    else if (choice == 10)
    {
        cout << "\nThank You for Using Hospital Management System!\n";
    }

    // Handle invalid choice
    else
    {
        cout << "\nInvalid Choice! Try Again.\n";
    }

} while (choice != 10);

return 0;
}
