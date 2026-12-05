#include<iostream>
#include<string>
#include<limits>
using namespace std;

struct Visa {
    int id;
    string visa;
    string purpose;
};
struct Applicant {
    string name;
    int id;
    int age;
    string education;
    int experience;
    int purpose;
    string suggestedVisa;
};
class Node {
public:
    Applicant data;
    Node* next;
    Node(Applicant a) { data = a; next = nullptr; }
};
class LinkedList {
public:
    Node* head = nullptr;

    void insert(Applicant a) {
        Node* newnode = new Node(a);
        if (head == nullptr) head = newnode;
        else {
            Node* temp = head;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newnode;
        }
    }

    void display() {
        if (head == nullptr) {
            cout << "\nNo Records Found!\n";
            return;
        }
        cout << "\n===== APPLICANT RECORDS =====\n";
        Node* temp = head;
        while (temp != nullptr) {
            cout << "\nName: " << temp->data.name;
            cout << "\nID: " << temp->data.id;
            cout << "\nAge: " << temp->data.age;
            cout << "\nEducation: " << temp->data.education;
            cout << "\nExperience: " << temp->data.experience;
            cout << "\nVisa: " << temp->data.suggestedVisa;
            cout << "\n------------------------\n";
            temp = temp->next;
        }
    }

    ~LinkedList() {
        while (head) {
            Node* t = head;
            head = head->next;
            delete t;
        }
    }
};

// Safe integer input
int readInt(const string& msg) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a number.\n";
    }
}

string toLower(string s) {
    for (char& c : s) c = tolower(c);
    return s;
}

void displayVisa(Visa v[]) {
    for (int i = 0; i < 10; i++)
        cout << v[i].id << ". " << v[i].visa << " - " << v[i].purpose << endl;
}

string suggestVisa(Applicant a) {
    string edu = toLower(a.education);
    bool bachelor = (edu == "bachelor");
    bool masterPhd = (edu == "master" || edu == "phd");

    if (a.purpose == 1) return "F1 - Student Visa";
    else if (a.purpose == 2) return "J1 - Exchange Visa";
    else if (a.purpose == 3) return "B1 - Business Visa";
    else if (a.purpose == 4) return "B2 - Tourist Visa";
    else if (a.purpose == 5) {
        if (bachelor || masterPhd) return "H1B - Skilled Professional";
        return "No Preliminary Suggestion";
    }
    else if (a.purpose == 6) return "L1 - Company Transfer";
    else if (a.purpose == 7) return "O1 - Extraordinary Ability";
    else if (a.purpose == 8) {
        if (masterPhd) return "EB2 - Advanced Degree";
        else if (a.experience >= 2) return "EB3 - Employment Based";
        return "Further Qualification Required";
    }
    return "Invalid Purpose";
}

int main() {
    Visa type[10] = {
        {1, "F1", "Study"},
        {2, "J1", "Exchange Program"},
        {3, "B1", "Business Visit"},
        {4, "B2", "Tourism"},
        {5, "H1B", "Skilled Professional Job"},
        {6, "L1", "Company Transfer"},
        {7, "O1", "Extraordinary Ability"},
        {8, "EB1", "Priority Workers"},
        {9, "EB2", "Advanced Degree"},
        {10, "EB3", "Employment Based"}
    };

    LinkedList applicants;
    int choice;

    do {
        cout << "\n===== US VISA SUGGESTION SYSTEM =====";
        cout << "\n1. Display Visa Categories";
        cout << "\n2. Add Applicant";
        cout << "\n3. Display Applicants";
        cout << "\n0. Exit\n";
        choice = readInt("Enter Choice: ");

        if (choice == 1) {
            displayVisa(type);
        }
        else if (choice == 2) {
            Applicant a;
            a.id = readInt("\nEnter ID: ");
            cout << "Enter Name: ";
            getline(cin, a.name);
            a.age = readInt("Enter Age: ");
            cout << "Enter Education (Bachelor/Master/PhD): ";
            getline(cin, a.education);
            a.experience = readInt("Enter Experience (years): ");

            cout << "\n1. Study";
            cout << "\n2. Exchange Program";
            cout << "\n3. Business Visit";
            cout << "\n4. Tourism";
            cout << "\n5. Skilled Job";
            cout << "\n6. Company Transfer";
            cout << "\n7. Extraordinary Ability";
            cout << "\n8. Permanent Employment\n";
            a.purpose = readInt("Select Purpose: ");

            if (a.purpose >= 1 && a.purpose <= 8) {
                a.suggestedVisa = suggestVisa(a);
                cout << "\nSuggested Visa: " << a.suggestedVisa;
                applicants.insert(a);
                cout << "\nApplicant Record Saved!\n";
            } else {
                cout << "\nInvalid Purpose!\n";
            }
        }
        else if (choice == 3) {
            applicants.display();
        }
        else if (choice == 0) {
            cout << "\nProgram Closed!\n";
        }
        else {
            cout << "\nInvalid Choice!\n";
        }
    } while (choice != 0);

    return 0;
}
