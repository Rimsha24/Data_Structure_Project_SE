#include <iostream>
#include <string>
using namespace std;
class Patient {
public:
    int id, age;
    string name, disease, contact, doctor;
};
class PatientManagement {
    Patient p[100];
    int count = 0;
public:
    void addPatient() {
        if (count == 100) { cout << "Patient list is full!\n"; return; }
        cout << "Enter Patient ID: "; cin >> p[count].id;
        cout << "Enter Name: "; cin >> p[count].name;
        cout << "Enter Age: "; cin >> p[count].age;
        cout << "Enter Disease: "; cin >> p[count].disease;
        cout << "Enter Contact: "; cin >> p[count].contact;
        cout << "Enter Doctor Name: "; cin >> p[count].doctor;
        count++;
        cout << "Patient Added!\n";
    }
    void displayPatients() {
        if (count == 0) { cout << "No patients found!\n"; return; }
        for (int i = 0; i < count; i++) {
            cout << "\nID: " << p[i].id
                 << "\nName: " << p[i].name
                 << "\nAge: " << p[i].age
                 << "\nDisease: " << p[i].disease
                 << "\nContact: " << p[i].contact
                 << "\nDoctor: " << p[i].doctor << "\n";
        }
    }
    void searchPatient() {
        int id;
        cout << "Enter Patient ID: "; cin >> id;
        for (int i = 0; i < count; i++) {
            if (p[i].id == id) {
                cout << "Patient Found: " << p[i].name << "\n";
                return;
            }
        }
        cout << "Patient Not Found!\n";
    }
    void deletePatient() {
        int id;
        cout << "Enter Patient ID to delete: "; cin >> id;
        for (int i = 0; i < count; i++) {
            if (p[i].id == id) {
                for (int j = i; j < count - 1; j++) p[j] = p[j + 1];
                count--;
                cout << "Patient Deleted!\n";
                return;
            }
        }
        cout << "Patient Not Found!\n";
    }
    void updatePatient() {
        int id;
        cout << "Enter Patient ID: "; cin >> id;
        for (int i = 0; i < count; i++) {
            if (p[i].id == id) {
                cout << "Enter New Name: "; cin >> p[i].name;
                cout << "Enter New Age: "; cin >> p[i].age;
                cout << "Enter New Disease: "; cin >> p[i].disease;
                cout << "Enter New Contact: "; cin >> p[i].contact;
                cout << "Enter New Doctor: "; cin >> p[i].doctor;
                cout << "Patient Updated!\n";
                return;
            }
        }
        cout << "Patient Not Found!\n";
    }
    void sortPatients() {
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (p[j].id > p[j + 1].id) {
                    Patient temp = p[j];
                    p[j] = p[j + 1];
                    p[j + 1] = temp;
                }
            }
        }
        cout << "Patients Sorted By ID!\n";
    }
};
class Doctor {
public:
    int id;
    string name, specialization, availability, contact;
    Doctor* next;
};
class DoctorManagement {
    Doctor* head = NULL;
public:
    void addDoctor() {
        Doctor* n = new Doctor;
        cout << "Enter Doctor ID: "; cin >> n->id;
        cout << "Enter Name: "; cin >> n->name;
        cout << "Enter Specialization: "; cin >> n->specialization;
        cout << "Enter Availability: "; cin >> n->availability;
        cout << "Enter Contact: "; cin >> n->contact;
        n->next = head;
        head = n;
        cout << "Doctor Added!\n";
    }
    void displayDoctors() {
        Doctor* temp = head;
        if (temp == NULL) { cout << "No Doctors Found!\n"; return; }
        while (temp != NULL) {
            cout << "\nID: " << temp->id << "\nName: " << temp->name
                 << "\nSpecialization: " << temp->specialization
                 << "\nAvailability: " << temp->availability
                 << "\nContact: " << temp->contact << "\n";
            temp = temp->next;
        }
    }
    void searchDoctor() {
        int id;
        cout << "Enter Doctor ID: "; cin >> id;
        Doctor* temp = head;
        while (temp != NULL) {
            if (temp->id == id) { cout << "Doctor Found: " << temp->name << "\n"; return; }
            temp = temp->next;
        }
        cout << "Doctor Not Found!\n";
    }
    void deleteDoctor() {
        int id;
        cout << "Enter Doctor ID to delete: "; cin >> id;
        Doctor *temp = head, *prev = NULL;
        while (temp != NULL) {
            if (temp->id == id) {
                if (prev == NULL) head = temp->next;
                else prev->next = temp->next;
                delete temp;
                cout << "Doctor Deleted!\n";
                return;
            }
            prev = temp;
            temp = temp->next;
        }
        cout << "Doctor Not Found!\n";
    }
    void updateDoctor() {
        int id;
        cout << "Enter Doctor ID: "; cin >> id;
        Doctor* temp = head;
        while (temp != NULL) {
            if (temp->id == id) {
                cout << "Enter New Name: "; cin >> temp->name;
                cout << "Enter New Specialization: "; cin >> temp->specialization;
                cout << "Enter New Availability: "; cin >> temp->availability;
                cout << "Enter New Contact: "; cin >> temp->contact;
                cout << "Doctor Updated!\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Doctor Not Found!\n";
    }
};
class AppointmentQueue {
    class Node {
    public:
        string name;
        Node* next;
        Node(string n) { name = n; next = NULL; }
    };
    Node* front = NULL;
    Node* rear = NULL;
public:
    void enqueue() {
        string name;
        cout << "Enter Patient Name: "; cin >> name;
        Node* n = new Node(name);
        if (rear == NULL) front = rear = n;
        else {
            rear->next = n;
            rear = n;
        }
        cout << "Appointment Added!\n";
    }
    void dequeue() {
        if (front == NULL) { cout << "Queue is Empty!\n"; return; }
        Node* temp = front;
        cout << "Serving Patient: " << temp->name << "\n";
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
    }
    void display() {
        if (front == NULL) { cout << "No Waiting Patients!\n"; return; }
        Node* temp = front;
        cout << "Waiting List:\n";
        while (temp != NULL) {
            cout << temp->name << "\n";
            temp = temp->next;
        }
    }
};
class EmergencyQueue {
    class Node {
    public:
        string name;
        int priority;
        Node* next;
        Node(string n, int p) { name = n; priority = p; next = NULL; }
    };
    Node* front = NULL;
public:
    void addEmergency() {
        string name;
        int priority;
        cout << "Enter Patient Name: "; cin >> name;
        cout << "Enter Priority (1=High, 2=Medium, 3=Low): "; cin >> priority;
        if (priority < 1 || priority > 3) {
            cout << "Invalid Priority!\n";
            return;
        }
        Node* n = new Node(name, priority);
        if (front == NULL || priority < front->priority) {
            n->next = front;
            front = n;
        } else {
            Node* temp = front;
            while (temp->next != NULL && temp->next->priority <= priority)
                temp = temp->next;
            n->next = temp->next;
            temp->next = n;
        }
        cout << "Emergency Patient Added!\n";
    }
    void serveEmergency() {
        if (front == NULL) { cout << "No Emergency Patients!\n"; return; }
        Node* temp = front;
        cout << "Serving: " << temp->name
             << " (Priority " << temp->priority << ")\n";
        front = front->next;
        delete temp;
    }
    void displayEmergency() {
        if (front == NULL) { cout << "No Emergency Patients!\n"; return; }
        Node* temp = front;
        while (temp != NULL) {
            cout << temp->name << " - Priority: " << temp->priority << "\n";
            temp = temp->next;
        }
    }
};
class MedicalHistory {
    class Node {
    public:
        string record;
        Node* next;
        Node(string r) { record = r; next = NULL; }
    };
    Node* top = NULL;
public:
    void push() {
        string record;
        cout << "Enter Medical Record: "; cin >> record;
        Node* n = new Node(record);
        n->next = top;
        top = n;
        cout << "Record Added!\n";
    }
    void peek() {
        if (top == NULL) { cout << "History is Empty!\n"; return; }
        cout << "Latest Record: " << top->record << "\n";
    }
    void pop() {
        if (top == NULL) { cout << "History is Empty!\n"; return; }
        Node* temp = top;
        cout << "Removed Record: " << temp->record << "\n";
        top = top->next;
        delete temp;
    }
    void display() {
        if (top == NULL) { cout << "History is Empty!\n"; return; }
        Node* temp = top;
        cout << "Medical History (Latest First):\n";
        while (temp != NULL) {
            cout << temp->record << "\n";
            temp = temp->next;
        }
    }
};
int main() {
    PatientManagement patients;
    DoctorManagement doctors;
    AppointmentQueue appointments;
    EmergencyQueue emergencies;
    MedicalHistory history;
    int choice, op;
    do {
        cout << "\n===== HOSPITAL MANAGEMENT SYSTEM =====\n";
        cout << "1. Patient Management (Array)\n";
        cout << "2. Doctor Management (Linked List)\n";
        cout << "3. Appointment Management (Linked List Queue)\n";
        cout << "4. Emergency Management (Priority Queue - Linked List)\n";
        cout << "5. Medical History (Linked List Stack)\n";
        cout << "0. Exit\nEnter Choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            cout << "\n1.Add  2.Delete  3.Search  4.Update  5.Display  6.Sort\n";
            cin >> op;
            switch (op) {
                case 1: patients.addPatient(); break;
                case 2: patients.deletePatient(); break;
                case 3: patients.searchPatient(); break;
                case 4: patients.updatePatient(); break;
                case 5: patients.displayPatients(); break;
                case 6: patients.sortPatients(); break;
                default: cout << "Invalid Choice!\n";
            }
            break;
        case 2:
            cout << "\n1.Add Doctor  2.Delete Doctor  3.Search Doctor  4.Update Doctor  5.Display Doctors\n";
            cin >> op;
            switch (op) {
                case 1: doctors.addDoctor(); break;
                case 2: doctors.deleteDoctor(); break;
                case 3: doctors.searchDoctor(); break;
                case 4: doctors.updateDoctor(); break;
                case 5: doctors.displayDoctors(); break;
                default: cout << "Invalid Choice!\n";
            }
            break;
        case 3:
            cout << "\n1.Enqueue (Add Appointment)\n2.Dequeue (Serve Patient)\n3.Display Waiting List\n";
            cin >> op;
            switch (op) {
                case 1: appointments.enqueue(); break;
                case 2: appointments.dequeue(); break;
                case 3: appointments.display(); break;
                default: cout << "Invalid Choice!\n";
            }
            break;
        case 4:
            cout << "\n1.Add Emergency Patient\n2.Serve Highest Priority\n3.Display Emergency List\n";
            cin >> op;
            switch (op) {
                case 1: emergencies.addEmergency(); break;
                case 2: emergencies.serveEmergency(); break;
                case 3: emergencies.displayEmergency(); break;
                default: cout << "Invalid Choice!\n";
            }
            break;
        case 5:
            cout << "\n1.Push (Add Medical Record)\n2.Peek (View Latest)\n3.Pop (Remove Latest)\n4.Display History\n";
            cin >> op;
            switch (op) {
                case 1: history.push(); break;
                case 2: history.peek(); break;
                case 3: history.pop(); break;
                case 4: history.display(); break;
                default: cout << "Invalid Choice!\n";
            }
            break;
        case 0:
            cout << "Thank You!\n";
            break;
        default:
            cout << "Invalid Choice!\n";
        }
    } while (choice != 0);

    return 0;
}