#include <iostream>
#include <string>
using namespace std;
class Node
{
public:
    int bookID;
    string studentName;
    Node* next;

    Node(int id, string name)
    {
        bookID = id;
        studentName = name;
        next = NULL;
    }
};
class Library
{
public:
    int bookID[100];
    string bookName[100];
    int copies[100];
    int totalBooks = 0;
    Node* head = NULL;
    int returnedStack[100];
    int top = -1;
    string studentQueue[100];
    int requestBook[100];
    int front = 0;
    int rear = -1;
    int queueCount = 0;
    void addBook()
    {
        if (totalBooks == 100)
        {
            cout << "Library is full!";
            return;
        }
        cout << "Enter Book ID: ";
        cin >> bookID[totalBooks];
        cout << "Enter Book Name: ";
        cin >> bookName[totalBooks];
        cout << "Enter Copies: ";
        cin >> copies[totalBooks];
        totalBooks++;
        cout << "Book Added Successfully!\n";
    }
    void displayBooks()
    {
        if (totalBooks == 0)
        {
            cout << "No Books Available!\n";
            return;
        }
        for (int i = 0; i < totalBooks; i++)
        {
            cout << "\nBook ID: " << bookID[i];
            cout << "\nBook Name: " << bookName[i];
            cout << "\nAvailable Copies: " << copies[i];
            cout << "\n------------------\n";
        }
    }
    void searchBook()
    {
        int id, found = 0;
        cout << "Enter Book ID: ";
        cin >> id;
        for (int i = 0; i < totalBooks; i++)
        {
            if (bookID[i] == id)
            {
                cout << "Book Found!\n";
                cout << "Name: " << bookName[i] << endl;
                cout << "Copies: " << copies[i] << endl;
                found = 1;
                break;
            }
        }
        if (found == 0)
        {
            cout << "Book Not Found!\n";
        }
    }
    void issueBook()
    {
        int id, found = -1;
        string name;
        cout << "Enter Student Name: ";
        cin >> name;
        cout << "Enter Book ID: ";
        cin >> id;
        for (int i = 0; i < totalBooks; i++)
        {
            if (bookID[i] == id)
            {
                found = i;
                break;
            }
        }
        if (found == -1)
        {
            cout << "Book Not Found!\n";
        }
        else if (copies[found] == 0)
        {
            cout << "Book is not available!\n";
        }
        else
        {
            copies[found]--;
            Node* newNode = new Node(id, name);
            newNode->next = head;
            head = newNode;
            cout << "Book Issued Successfully!\n";
        }
    }
    void returnBook()
    {
        int id;
        cout << "Enter Book ID to Return: ";
        cin >> id;
        Node* temp = head;
        Node* previous = NULL;
        while (temp != NULL)
        {
            if (temp->bookID == id)
            {
                if (previous == NULL)
                {
                    head = temp->next;
                }
                else
                {
                    previous->next = temp->next;
                }
                delete temp;
                for (int i = 0; i < totalBooks; i++)
                {
                    if (bookID[i] == id)
                    {
                        copies[i]++;
                        break;
                    }
                }
                if (top < 99)
                {
                    top++;
                    returnedStack[top] = id;
                }
                cout << "Book Returned Successfully!\n";
                return;
            }
            previous = temp;
            temp = temp->next;
        }
        cout << "Issued Book Record Not Found!\n";
    }
    void displayIssued()
    {
        Node* temp = head;

        if (temp == NULL)
        {
            cout << "No Issued Books!\n";
            return;
        }
        while (temp != NULL)
        {
            cout << "\nBook ID: " << temp->bookID;
            cout << "\nStudent: " << temp->studentName;
            cout << "\n------------------\n";
            temp = temp->next;
        }
    }
    void displayReturned()
    {
        if (top == -1)
        {
            cout << "No Returned Books!\n";
            return;
        }

        cout << "Recently Returned Books:\n";

        for (int i = top; i >= 0; i--)
        {
            cout << returnedStack[i] << endl;
        }
    }
    void addReservation()
    {
        if (queueCount == 100)
        {
            cout << "Reservation Queue is Full!\n";
            return;
        }

        cout << "Enter Student Name: ";
        cin >> studentQueue[(rear + 1) % 100];

        cout << "Enter Book ID: ";
        cin >> requestBook[(rear + 1) % 100];

        rear = (rear + 1) % 100;
        queueCount++;

        cout << "Reservation Added Successfully!\n";
    }
    void serveReservation()
    {
        if (queueCount == 0)
        {
            cout << "No Pending Reservations!\n";
            return;
        }

        int id = requestBook[front];
        int found = -1;

        for (int i = 0; i < totalBooks; i++)
        {
            if (bookID[i] == id)
            {
                found = i;
                break;
            }
        }

        if (found == -1 || copies[found] == 0)
        {
            cout << "Requested Book is not available!\n";
            return;
        }

        copies[found]--;

        Node* newNode = new Node(id, studentQueue[front]);
        newNode->next = head;
        head = newNode;

        cout << "Reservation Served!\n";
        cout << "Student: " << studentQueue[front] << endl;

        front = (front + 1) % 100;
        queueCount--;
    }
    void displayQueue()
    {
        if (queueCount == 0)
        {
            cout << "No Reservations!\n";
            return;
        }

        int temp = front;

        for (int i = 0; i < queueCount; i++)
        {
            cout << "\nStudent: " << studentQueue[temp];
            cout << "\nBook ID: " << requestBook[temp];

            temp = (temp + 1) % 100;
        }
    }

};

int main()
{
    Library L;
    int choice;

    do
    {
        cout << "\n===== LIBRARY MANAGEMENT SYSTEM =====\n";

        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Display Issued Books\n";
        cout << "7. Display Returned Books\n";
        cout << "8. Add Reservation\n";
        cout << "9. Serve Reservation\n";
        cout << "10. Display Reservation Queue\n";
        cout << "0. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            L.addBook();
            break;

        case 2:
            L.displayBooks();
            break;

        case 3:
            L.searchBook();
            break;

        case 4:
            L.issueBook();
            break;

        case 5:
            L.returnBook();
            break;

        case 6:
            L.displayIssued();
            break;

        case 7:
            L.displayReturned();
            break;

        case 8:
            L.addReservation();
            break;

        case 9:
            L.serveReservation();
            break;

        case 10:
            L.displayQueue();
            break;

        case 0:
            cout << "Thank You!";
            break;

        default:
            cout << "Invalid Choice!";
        }

    } while (choice != 0);

    return 0;
}