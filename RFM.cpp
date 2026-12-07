#include<iostream>
#include<fstream>
#include<string>
using namespace std;

class filehandling
{
public:
    void fileinput(string filename, string data)
    {
        ofstream inn(filename,ios::app);
        if(inn.is_open())
        {
            inn<<data<<endl;
            inn.close();
        }
        else
        {
            cout<<"file not created!"<<endl;
        }

    }   


void fileprint (string filename)
{
ifstream out(filename);
{
    string line;
if(out.is_open())
{
while(getline(out,line))
{
cout<<line<<endl;
}  
out.close();
}
else
{
    cout<<"file not found!"<<endl;
} 
}

}
};

class login
{
public:
string email;
string password;


void getinput()
{
    cout<<"Enter the email: ";
    cin>>email;
    cout<<"Enter the password: ";
    cin>>password;
 
}

};

class accountnode
{
public: 
string email;
string password;
string role;
accountnode *next;

accountnode(string email, string password, string role)
{
    this->email=email;
    this->password=password;
    this->role=role;
    next=NULL;

}

};

class accountmanager
{

accountnode *head;
filehandling f;
string filename="accounts.txt";

public:
    accountmanager()
    {
        head = NULL;

        // Rerun par file se purana data parh kar Singly Linked List mein bharne ka loop
        ifstream in(filename);
        if (in.is_open())
        {
            string e, p, r;
            while (in >> e >> p >> r)
            {
                accountnode *n = new accountnode(e, p, r);
                if (head == NULL)
                {
                    head = n;
                }
                else
                {
                    accountnode *temp = head;
                    while (temp->next != NULL)
                    {
                        temp = temp->next;
                    }
                    temp->next = n;
                }
            }
            in.close();
        }
    }


void insertaccount(string email, string password, string role)
{
    accountnode *n=new accountnode(email,password,role);
    if(head==NULL)
    {
        head=n;
    }
    else
    {
        accountnode *temp=head;
        while(temp->next!=NULL)
        {
            temp=temp->next;
        }
        temp->next=n;
    }
    f.fileinput(filename,email+" "+password+" "+role);
}

void signup()
{
    string email,password,role;
    cout<<"Enter the email: ";
    cin>>email;
    cout<<"Enter the password: ";
    cin>>password;
    cout<<"Enter the role: ";
    cin>>role;
    insertaccount(email,password,role);
    cout<<"Account created successfully!"<<endl;

}


string verifylogin(string email, string password)
{
    accountnode *temp=head;
    while(temp!=NULL)
    {
        if(temp->email==email && temp->password==password)
        {
            return temp->role;
        }
        temp=temp->next;
    }
    return "Invalid email and password! try again!";

}

};

class propertynode
{
 public:

string propertyname;
string location;
string contact;
propertynode *next;
propertynode*prev;

propertynode(string propertyname,string location,string contact)

{
    this->propertyname=propertyname;
    this->location=location;
    this->contact=contact;
    next=NULL;
    prev=NULL;
}
};

class propertycatalogue
{

propertynode*head;
propertynode*tail;

filehandling f;
string filename="property.txt";

public:
    propertycatalogue()
    {
        head=NULL;
        tail=NULL;

        
        ifstream in(filename);
        if (in.is_open())
        {
            string pname, loc, cont;
            while (in >> pname >> loc >> cont)
            {
                propertynode *n = new propertynode(pname, loc, cont);
                if (head == NULL)
                {
                    head = n;
                    tail = n;
                }
                else
                {
                    tail->next = n;
                    n->prev = tail;
                    tail = n;
                }
            }
            in.close();
        }
    }

void addproperty(string propertyname,string location,string contact)
{
    propertynode *n=new propertynode(propertyname,location,contact);
    if(head==NULL)
    {
        head=n;
        tail=n;
    }
    else
    {
        tail->next=n;
        n->prev=tail;
        tail=n;
    }
    f.fileinput(filename,propertyname+" "+location+" "+contact);

}


void browseproperties()
{
    propertynode *temp=head;
    while(temp!=NULL)
    {
        cout<<"Property Name: "<<temp->propertyname<<endl;
        cout<<"Location: "<<temp->location<<endl;
        cout<<"Contact: "<<temp->contact<<endl;
        cout<<"------------------------"<<endl;
        temp=temp->next;
    }
}


void searchpropertyname(string propertyname)
{
    propertynode *temp=head;
    while(temp!=NULL)
    {
        if(temp->propertyname==propertyname)
        {
            cout<<"Property Name: "<<temp->propertyname<<endl;
            cout<<"Location: "<<temp->location<<endl;
            cout<<"Contact: "<<temp->contact<<endl;
            return;
        }
        temp=temp->next;
    }
    cout<<"Property not found!"<<endl;
}

void searchlocation(string location)
{
    propertynode *temp=head;
    while(temp!=NULL)
    {
        if(temp->location==location)
        {
            cout<<"Property Name: "<<temp->propertyname<<endl;
            cout<<"Location: "<<temp->location<<endl;
            cout<<"Contact: "<<temp->contact<<endl;
            cout<<"------------------------"<<endl;
        }
        temp=temp->next;
    }

}

void sortbyname()
{
    if (head == NULL || head->next == NULL)
    {
        browseproperties();
        return;
    }

    bool swapped;
    do
    {
        swapped = false;
        propertynode *current = head;
        while (current->next != NULL)
        {
            if (current->propertyname > current->next->propertyname)
            {
                swap(current->propertyname, current->next->propertyname);
                swap(current->location, current->next->location);
                swap(current->contact, current->next->contact);
                swapped = true;
            }
            current = current->next;
        }
    } while (swapped);

    browseproperties();
}

};

class historynode
{
public:
string query;
historynode *next;

historynode(string query)
{
    this->query=query;
    next=NULL;  
}

};

class searchhistory
{
historynode *top;
filehandling f;

public:
searchhistory()
{
    top=NULL;

    ifstream in("history.txt");
    if (in.is_open())
    {
        string q;
        while (getline(in, q))
        {
            historynode *n = new historynode(q);
            n->next = top;
            top = n;
        }
        in.close();
    }
}
void addquery(string query)
{
    historynode *n=new historynode(query);
    n->next=top;
    top=n;
    f.fileinput("history.txt",query);
}

void pop()
{
    if(top==NULL)
    {
        cout<<"No search history!"<<endl;
        return;
    }
    historynode *temp=top;
    top=top->next;
    delete temp; 
}

void displayhistory()
{
    if(top==NULL)
    {
        cout<<"No search history!"<<endl;
        return;
    }
    historynode *temp=top;
    while(temp!=NULL)
    {
        cout<<temp->query<<endl;
        temp=temp->next;
    }


}

};

class bookingnode
{

public:
string propertyname;
string status;
bookingnode *next;

bookingnode(string propertyname,string status)
{
    this->propertyname=propertyname;
    this->status=status;
    next=NULL;
}
};

class bookingqueue
{
bookingnode*front;
bookingnode*rear;
filehandling f;
public:
bookingqueue()
{
    front=NULL;
    rear=NULL;

    ifstream in("bookings.txt");
    if (in.is_open())
    {
        string pname, stat;
        while (in >> pname >> stat)
        {
            bookingnode *n = new bookingnode(pname, stat);
            if (rear == NULL)
            {
                front = n;
                rear = n;
            }
            else
            {
                rear->next = n;
                rear = n;
            }
        }
        in.close();
    }


}


void enqueue(string propertyname,string status)
{
    bookingnode *n=new bookingnode(propertyname,status);
    if(rear==NULL)
    {
        front=n;
        rear=n;
    }
    else
    {
        rear->next=n;
        rear=n;
    }
    f.fileinput("bookings.txt",propertyname+" "+status);

}

void dequeue()
    {
        if (front == NULL)
        {
            cout << "No requests found!\n";
            return;
        }

        bookingnode *temp = front;
        cout << "\n--- Processing Oldest Booking Request (FIFO) ---\n";
        cout << "Property: " << temp->propertyname << endl;
        cout << "Current Status: " << temp->status << endl;

        int decision;
        cout << "1. Approve Booking\n2. Reject Booking\nChoice: ";
        cin >> decision;

        if (decision == 1)
            cout << "Booking APPROVED for " << temp->propertyname << "!\n";
        else if (decision == 2)
            cout << "Booking REJECTED for " << temp->propertyname << "!\n";
        else
            cout << "Invalid choice!\n";

        front = front->next;
        if (front == NULL)
        {
            rear = NULL;
        }
        delete temp;
    }


void displaybookings()
{
    if(front==NULL)
    {
        cout<<"No bookings!"<<endl;
        return;
    }
    bookingnode *temp=front;
    while(temp!=NULL)
    {
        cout<<"Property Name: "<<temp->propertyname<<endl;
        cout<<"Status: "<<temp->status<<endl;
        cout<<"------------------------"<<endl;
        temp=temp->next;
    }

}

};


void ownerDashboard(propertycatalogue &catalogue)
{
    bookingqueue bookings;
    int choice;
    do
    {
        cout << "\n========== OWNER DASHBOARD (RenterFinderMirpur) ==========\n";
        cout << "1. Add New Property\n";
        cout << "2. Browse All Properties\n";
        cout << "3. Search Property by Location\n";
        cout << "4. Sort Properties by Name (A-Z)\n";
        cout << "5. View / Process Booking Requests (Queue - Coming Next)\n";
        cout << "0. Logout\n";
        cout << "\n===========================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string pname, loc, contact;
            cout << "Enter Property Name (use _ instead of spaces): ";
            cin >> pname;
            cout << "Enter Location (use _ instead of spaces): ";
            cin >> loc;
            cout << "Enter Contact Number: ";
            cin >> contact;

            catalogue.addproperty(pname, loc, contact);
            cout << "Property added successfully!\n";
        }
        else if (choice == 2)
        {
            catalogue.browseproperties();
        }
        else if (choice == 3)
        {
            string loc;
            cout << "Enter Location to search: ";
            cin >> loc;
            catalogue.searchlocation(loc);
        }
        else if (choice == 4)
        {
            catalogue.sortbyname();
        }
        else if (choice == 5)
        {
            bookings.displaybookings();
        }
        else if (choice == 0)
        {
            cout << "Logging out from Owner Dashboard...\n";
        }
        else
        {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);
}

void tenantDashboard(propertycatalogue &catalogue, searchhistory &history)
{
    bookingqueue bookings;
    int choice;
    do
    {
        cout << "\n========== TENANT DASHBOARD (RenterFinderMirpur) ==========\n";
        cout << "1. Browse All Properties\n";
        cout << "2. Search Property by Location (Saves to History)\n";
        cout << "3. Sort Properties by Name (A-Z)\n";
        cout << "4. View Recent Search History (Stack - LIFO)\n";
        cout << "5. Remove Last Search Entry (Pop Stack)\n";
        cout << "6. Request Property Booking(Queue)\n";
        cout << "0. Logout\n";
        cout << "\n=============================================================\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            catalogue.browseproperties();
        }
        else if (choice == 2)
        {
            string loc;
            cout << "Enter Location to search: ";
            cin >> loc;

            catalogue.searchlocation(loc);
            history.addquery(loc); // Stack mein push
        }
        else if (choice == 3)
        {
            catalogue.sortbyname();
        }
        else if (choice == 4)
        {
            cout << "\n--- Recent Search History ---\n";
            history.displayhistory();
        }
        else if (choice == 5)
        {
            history.pop();
            cout << "Latest search entry removed from history.\n";
        }
        else if (choice == 6)
        {
            string pname;
            catalogue.browseproperties(); // User ko reference ke liye list dikha di
            cout << "Enter Property Name to book (use _ instead of spaces): ";
            cin >> pname;

            bookings.enqueue(pname, "status");
        }
        else if (choice == 0)
        {
            cout << "Logging out from Tenant Dashboard...\n";
        }
        else
        {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 0);
};

int main()
{
    accountmanager accounts;
    propertycatalogue catalogue;
    searchhistory history;
    login auth;

    int mainChoice;
    do
    {
        cout << "\n========================================================\n";
        cout << "      WELCOME TO RENTER FINDER MIRPUR (RFM)\n";
        cout << "========================================================\n";
        cout << "1. Sign Up (Create New Account)\n";
        cout << "2. Login\n";
        cout << "0. Exit Program\n";
        cout << "\n========================================================\n";
        cout << "Select an option: ";
        cin >> mainChoice;

         if (mainChoice == 1)
        {
            string name, email, password, role;
            cout << "\n--- Create Account ---\n";
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Email: ";
            cin >> email;
            cout << "Enter Password: ";
            cin >> password;

            cout << "Select Account Type:\n";
            cout << "1. Property Owner\n";
            cout << "2. Tenant\n";
            cout << "Choice: ";
            int roleChoice;
            cin >> roleChoice;

            if (roleChoice == 1)
                role = "Owner";
            else if (roleChoice == 2)
                role = "Tenant";
            else
            {
                cout << "Invalid role! Defaulting to Tenant.\n";
                role = "Tenant";
            }

            accounts.insertaccount(email, password, role);
            cout << "Account created as " << role << "! Login your account to continue.\n";
        }

        else if (mainChoice == 2)
        {
            string email, password;
            cout << "\n--- Login ---\n";
            cout << "Enter Email: ";
            cin >> email;
            cout << "Enter Password: ";
            cin >> password;

            string role = accounts.verifylogin(email, password);

            if (role == "Owner" || role == "owner")
            {
                ownerDashboard(catalogue);
            }
            else if (role == "Tenant" || role == "tenant")
            {
                tenantDashboard(catalogue, history);
            }
            else
            {
                cout << "Invalid credentials! account not found!\n";
            }
        }
        else if (mainChoice == 0)
        {
            cout << "THanks for using RFM.\n";
        }
        else
        {
            cout << "invalid choice, try again!\n";
        }

    } while (mainChoice != 0 || mainChoice>!2);

    return 0;
}

















