#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>
#include <cmath>
#include <sstream>
#include <cstdlib>
#include <vector>
using namespace std;

const int MAX_SLOTS = 10;
const int MAX_STACK = 100;
const int MAX_NUMBER_LEN = 15;      

string trim(const string& s) {
    size_t b = 0, e = s.size();
    while (b < e && isspace(static_cast<unsigned char>(s[b]))) ++b;
    while (e > b && isspace(static_cast<unsigned char>(s[e - 1]))) --e;
    return s.substr(b, e - b);
}

void readLine(string& s) {
    if (!getline(cin, s)) { cout << "\nInput ended. Exiting program.\n"; exit(0); }
}

bool readInt(int& x) {
    string s; readLine(s); s = trim(s);
    size_t i = (!s.empty() && (s[0] == '-' || s[0] == '+')) ? 1 : 0;
    if (i >= s.size() || s.size() - i > 9) return false;
    for (size_t k = i; k < s.size(); ++k)
        if (!isdigit(static_cast<unsigned char>(s[k]))) return false;
    x = stoi(s);
    return true;
}

bool readWord(string& out) {
    string s; readLine(s); s = trim(s);
    if (s.empty()) { cout << "Error: input cannot be empty.\n"; return false; }
    if (s.find(' ') != string::npos) { cout << "Error: spaces are not allowed here.\n"; return false; }
    out = s;
    return true;
}

bool readRegNo(const string& prompt, string& out) {
    cout << prompt;
    string s;
    if (!readWord(s)) return false;
    if (s.size() < 3 || s.size() > 12) {
        cout << "Error: registration number must be 3 to 12 characters long.\n"; return false;
    }
    for (char& c : s) {
        if (!isalnum(static_cast<unsigned char>(c)) && c != '-') {
            cout << "Error: only letters, digits and '-' are allowed in a registration number.\n"; return false;
        }
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }
    out = s;
    return true;
}

void reportStackOverflow() {
    cout << "Stack overflow! The array stack is full (capacity " << MAX_STACK << "); push rejected.\n";
}
const string OVERFLOW_RESULT = "Invalid expression (stack overflow)";


string normalizeVehicleType(const string& t) {
    string l;
    for (char c : t) l += static_cast<char>(tolower(static_cast<unsigned char>(c)));
    if (l == "car") return "Car";
    if (l == "bike") return "Bike";
    if (l == "van") return "Van";
    return "";
}

bool readVehicleType(string& out) {
    string t;
    while (true) {
        cout << "Vehicle type (Car/Bike/Van): ";
        readLine(t); t = trim(t);
        string n = normalizeVehicleType(t);
        if (!n.empty()) { out = n; return true; }
        cout << "Error: invalid vehicle type '" << t << "'. Only Car, Bike or Van are allowed.\n";
    }
}

string fmtNum(double v) { ostringstream o; o << setprecision(10) << v; return o.str(); }

// Structure
struct Vehicle {
    string regNo;
    string type;
    int slot;
    int entryHour;
    int duration;
    double fee;
};

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}
int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}
bool rightAssociative(char c) { return c == '^'; }

// Stack
class CharStack {
    char a[MAX_STACK];
    int topIndex;
public:
    CharStack() : topIndex(-1) {}
    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == MAX_STACK - 1; }
    bool push(char x) { if (isFull()) { reportStackOverflow(); return false; } a[++topIndex] = x; return true; }
    char pop() { if (isEmpty()) return '\0'; return a[topIndex--]; }
    char topValue() const { return isEmpty() ? '\0' : a[topIndex]; }
};

// Stack
class StringStack {
    string a[MAX_STACK];
    int topIndex;
public:
    StringStack() : topIndex(-1) {}
    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == MAX_STACK - 1; }
    bool push(const string& x) { if (isFull()) { reportStackOverflow(); return false; } a[++topIndex] = x; return true; }
    string pop() { if (isEmpty()) return ""; return a[topIndex--]; }
    string topValue() const { return isEmpty() ? "" : a[topIndex]; }
    void displayTopFirst() const {
        if (isEmpty()) { cout << "Stack is empty.\n"; return; }
        for (int i = topIndex; i >= 0; --i) cout << "- " << a[i] << "\n";
    }
};

// Stack
class LinkedStringStack {
    struct Node { string data; Node* next; Node(const string& d) : data(d), next(nullptr) {} };
    Node* topNode;
public:
    LinkedStringStack() : topNode(nullptr) {}
    ~LinkedStringStack() { while (!isEmpty()) pop(); }
    LinkedStringStack(const LinkedStringStack&) = delete;
    LinkedStringStack& operator=(const LinkedStringStack&) = delete;
    bool isEmpty() const { return topNode == nullptr; }
    bool isFull() const { return false; }
    bool push(const string& x) {
        Node* n = new Node(x); n->next = topNode; topNode = n;
        return true;
    }
    string pop() {
        if (isEmpty()) return "";
        Node* temp = topNode; string value = temp->data;
        topNode = topNode->next; delete temp; return value;
    }
    string topValue() const { return isEmpty() ? "" : topNode->data; }
    void display() const {
        if (isEmpty()) { cout << "No recent activities.\n"; return; }
        Node* cur = topNode;
        while (cur) { cout << "- " << cur->data << "\n"; cur = cur->next; }
    }
};

// Stack
class DoubleStack {
    double a[MAX_STACK];
    int topIndex;
public:
    DoubleStack() : topIndex(-1) {}
    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == MAX_STACK - 1; }
    bool push(double x) { if (isFull()) { reportStackOverflow(); return false; } a[++topIndex] = x; return true; }
    double pop() { if (isEmpty()) return 0; return a[topIndex--]; }
    double topValue() const { return isEmpty() ? 0 : a[topIndex]; }
};

struct Action {
    int kind; 
    Vehicle vehicle;
};
// Stack
class ActionStack {
    Action a[MAX_STACK];
    int topIndex;
public:
    ActionStack() : topIndex(-1) {}
    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == MAX_STACK - 1; }
    void clear() { topIndex = -1; }
    bool push(const Action& x) {
        if (isFull()) {
            cout << "Note: undo history is full (" << MAX_STACK << " actions). Oldest action discarded.\n";
            for (int i = 1; i <= topIndex; ++i) a[i - 1] = a[i];
            --topIndex;
        }
        a[++topIndex] = x;
        return true;
    }
    Action pop() { Action x{}; if (!isEmpty()) x = a[topIndex--]; return x; }
    Action topValue() const { return isEmpty() ? Action{} : a[topIndex]; }
};

// Singly Linked List
class SinglyLinkedList {
public:
    struct Node {
        Vehicle data;
        Node* next;
        Node(const Vehicle& v) : data(v), next(nullptr) {}
    };
private:
    Node* head;
    Node* tail;
public:
    SinglyLinkedList() : head(nullptr), tail(nullptr) {}
    static size_t nodeSize() { return sizeof(Node); }   
    ~SinglyLinkedList() { RemoveAll(); }
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;
    Node* getHead() const { return head; }
    bool isEmpty() const { return head == nullptr; }

    Node* find(const string& key) const {
        Node* cur = head;
        while (cur) { if (cur->data.regNo == key) return cur; cur = cur->next; }
        return nullptr;
    }
    void AddToHead(const Vehicle& v) {
        Node* n = new Node(v); n->next = head; head = n;
        if (!tail) tail = n;
    }
    void AddToTail(const Vehicle& v) {
        Node* n = new Node(v);
        if (!head) head = tail = n;
        else { tail->next = n; tail = n; }
    }
    bool AddAfter(const string& key, const Vehicle& v) {
        Node* cur = find(key); if (!cur) return false;
        Node* n = new Node(v); n->next = cur->next; cur->next = n;
        if (tail == cur) tail = n;
        return true;
    }
    bool AddBefore(const string& key, const Vehicle& v) {
        if (!head) return false;
        if (head->data.regNo == key) { AddToHead(v); return true; }
        Node* cur = head;
        while (cur->next && cur->next->data.regNo != key) cur = cur->next;
        if (!cur->next) return false;
        Node* n = new Node(v); n->next = cur->next; cur->next = n; return true;
    }
    void AddSorted(const Vehicle& v) {
        if (!head || v.regNo < head->data.regNo) { AddToHead(v); return; }
        Node* cur = head;
        while (cur->next && cur->next->data.regNo < v.regNo) cur = cur->next;
        Node* n = new Node(v); n->next = cur->next; cur->next = n;
        if (!n->next) tail = n;
    }
    bool Remove(const string& key) {
        if (!head) return false;
        if (head->data.regNo == key) {
            Node* temp = head; head = head->next; delete temp;
            if (!head) tail = nullptr;
            return true;
        }
        Node* cur = head;
        while (cur->next && cur->next->data.regNo != key) cur = cur->next;
        if (!cur->next) return false;
        Node* temp = cur->next; cur->next = temp->next;
        if (tail == temp) tail = cur;
        delete temp; return true;
    }
    void RemoveAll() {
        while (head) { Node* temp = head; head = head->next; delete temp; }
        tail = nullptr;
    }
    bool MoveToHead(const string& key) {
        if (!head || head->data.regNo == key) return head != nullptr;
        Node* prev = head; while (prev->next && prev->next->data.regNo != key) prev = prev->next;
        if (!prev->next) return false;
        Node* target = prev->next; prev->next = target->next;
        if (tail == target) tail = prev;
        target->next = head; head = target; return true;
    }
    bool MoveToTail(const string& key) {
        if (!head) return false;
        Node* target = find(key); if (!target) return false;
        if (target == tail) return true;
        if (target == head) head = head->next;
        else {
            Node* prev = head; while (prev->next != target) prev = prev->next;
            prev->next = target->next;
        }
        tail->next = target; target->next = nullptr; tail = target; return true;
    }
    void traverse() const {
        if (!head) { cout << "No active vehicles.\n"; return; }
        Node* cur = head;
        cout << left << setw(16) << "Registration" << setw(10) << "Type" << setw(8) << "Slot" << "Entry hour\n";
        while (cur) {
            cout << left << setw(16) << cur->data.regNo << setw(10) << cur->data.type
                 << setw(8) << cur->data.slot << cur->data.entryHour << "\n";
            cur = cur->next;
        }
    }
    int count() const { int n = 0; Node* c = head; while (c) { ++n; c = c->next; } return n; }
};

// Doubly Linked List
class DoublyLinkedList {
    struct Node { Vehicle data; Node* prev; Node* next; Node(const Vehicle& v) : data(v), prev(nullptr), next(nullptr) {} };
    Node* head; Node* tail;
    Node* findNode(const string& key) const {
        Node* c = head; while (c && c->data.regNo != key) c = c->next; return c;
    }
public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}
    static size_t nodeSize() { return sizeof(Node); }
    ~DoublyLinkedList() { RemoveAll(); }
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;
    bool isEmpty() const { return head == nullptr; }
    bool contains(const string& key) const { return findNode(key) != nullptr; }

    void copyFrom(const DoublyLinkedList& other) {
        RemoveAll();
        for (Node* c = other.head; c; c = c->next) AddToTail(c->data);
    }
    void AddToHead(const Vehicle& v) {
        Node* n = new Node(v); n->next = head;
        if (head) head->prev = n; else tail = n;
        head = n;
    }
    void AddToTail(const Vehicle& v) {
        Node* n = new Node(v); n->prev = tail;
        if (tail) tail->next = n; else head = n;
        tail = n;
    }
    
    void insertAfterNode(Node* c, const Vehicle& v) {
        Node* n = new Node(v); n->prev = c; n->next = c->next;
        if (c->next) c->next->prev = n; else tail = n;
        c->next = n;
    }
    bool AddAfter(const string& key, const Vehicle& v) {
        Node* c = findNode(key); if (!c) return false;
        insertAfterNode(c, v); return true;
    }
    bool AddBefore(const string& key, const Vehicle& v) {
        Node* c = findNode(key); if (!c) return false;
        if (c == head) { AddToHead(v); return true; }
        Node* n = new Node(v); n->next = c; n->prev = c->prev;
        c->prev->next = n; c->prev = n; return true;
    }
    void AddSorted(const Vehicle& v) {
        if (!head || v.regNo < head->data.regNo) { AddToHead(v); return; }
        Node* c = head; while (c->next && c->next->data.regNo < v.regNo) c = c->next;
        insertAfterNode(c, v);
    }
    bool Remove(const string& key) {
        Node* c = findNode(key); if (!c) return false;
        if (c->prev) c->prev->next = c->next; else head = c->next;
        if (c->next) c->next->prev = c->prev; else tail = c->prev;
        delete c; return true;
    }
    
    bool RemoveLast(const string& key) {
        Node* c = tail; while (c && c->data.regNo != key) c = c->prev;
        if (!c) return false;
        if (c->prev) c->prev->next = c->next; else head = c->next;
        if (c->next) c->next->prev = c->prev; else tail = c->prev;
        delete c; return true;
    }
    void RemoveAll() {
        while (head) { Node* t = head; head = head->next; delete t; }
        tail = nullptr;
    }
    bool MoveToHead(const string& key) {
        Node* c = findNode(key); if (!c) return false;
        if (c == head) return true;
        c->prev->next = c->next;
        if (c->next) c->next->prev = c->prev; else tail = c->prev;
        c->prev = nullptr; c->next = head; head->prev = c; head = c; return true;
    }
    bool MoveToTail(const string& key) {
        Node* c = findNode(key); if (!c) return false;
        if (c == tail) return true;
        if (c->prev) c->prev->next = c->next; else head = c->next;
        c->next->prev = c->prev;
        c->next = nullptr; c->prev = tail; tail->next = c; tail = c; return true;
    }
    void displayForward() const {
        if (!head) { cout << "No parking history.\n"; return; }
        Node* c = head;
        cout << left << setw(16) << "Registration" << setw(10) << "Type" << setw(8) << "Slot" << setw(10) << "Hours" << "Fee\n";
        while (c) {
            cout << left << setw(16) << c->data.regNo << setw(10) << c->data.type << setw(8) << c->data.slot
                 << setw(10) << c->data.duration << fixed << setprecision(2) << c->data.fee << "\n";
            c = c->next;
        }
    }
    void displayBackward() const {
        if (!tail) { cout << "No parking history.\n"; return; }
        Node* c = tail; cout << "History (newest to oldest):\n";
        while (c) {
            cout << c->data.regNo << " | Slot " << c->data.slot << " | Fee Rs. "
                 << fixed << setprecision(2) << c->data.fee << "\n";
            c = c->prev;
        }
    }
};

string cleanExpression(const string& s) {
    string r; for (char c : s) if (!isspace(static_cast<unsigned char>(c))) r += c; return r;
}
string badChar(char c) { return string("invalid character '") + c + "'"; }

string infixError(const string& s) {
    if (s.empty()) return "expression is empty";
    bool expectOperand = true; int depth = 0;
    for (char c : s) {
        if (isalnum(static_cast<unsigned char>(c))) {
            if (!expectOperand) return "two operands in a row (missing operator)";
            expectOperand = false;
        } else if (c == '(') {
            if (!expectOperand) return "missing operator before '('";
            ++depth;
        } else if (c == ')') {
            if (expectOperand) return "missing operand before ')'";
            if (--depth < 0) return "unbalanced ')'";
        } else if (isOperator(c)) {
            if (expectOperand) return string("operator '") + c + "' has no left operand";
            expectOperand = true;
        } else return badChar(c);
    }
    if (expectOperand) return "expression ends with an operator or '('";
    if (depth != 0) return "unbalanced '('";
    return "";
}

string postfixError(const string& s) {
    if (s.empty()) return "expression is empty";
    int cnt = 0;
    for (char c : s) {
        if (isalnum(static_cast<unsigned char>(c))) ++cnt;
        else if (isOperator(c)) {
            if (cnt < 2) return string("operator '") + c + "' does not have two operands";
            --cnt;
        } else return badChar(c);
    }
    if (cnt != 1) return "too many operands (missing operator)";
    return "";
}
string prefixError(const string& s) {
    if (s.empty()) return "expression is empty";
    int cnt = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        char c = s[i];
        if (isalnum(static_cast<unsigned char>(c))) ++cnt;
        else if (isOperator(c)) {
            if (cnt < 2) return string("operator '") + c + "' does not have two operands";
            --cnt;
        } else return badChar(c);
    }
    if (cnt != 1) return "too many operands (missing operator)";
    return "";
}
string invalid(const string& why) { return "Invalid expression: " + why; }

// Infix to Postfix
string infixToPostfix(const string& input) {
    string s = cleanExpression(input), out; CharStack st;
    string e = infixError(s); if (!e.empty()) return invalid(e);
    for (char c : s) {
        if (isalnum(static_cast<unsigned char>(c))) out += c;
        else if (c == '(') { if (!st.push(c)) return OVERFLOW_RESULT; }
        else if (c == ')') {
            while (!st.isEmpty() && st.topValue() != '(') out += st.pop();
            st.pop();
        } else {
            while (!st.isEmpty() && isOperator(st.topValue()) &&
                   (precedence(st.topValue()) > precedence(c) ||
                    (precedence(st.topValue()) == precedence(c) && !rightAssociative(c))))
                out += st.pop();
            if (!st.push(c)) return OVERFLOW_RESULT;
        }
    }
    while (!st.isEmpty()) out += st.pop();
    return out;
}
string reverseAndSwap(const string& s) {
    string r;
    for (int i = (int)s.size() - 1; i >= 0; --i) {
        if (s[i] == '(') r += ')'; else if (s[i] == ')') r += '('; else r += s[i];
    }
    return r;
}

string infixToPrefix(const string& input) {
    string clean = cleanExpression(input);
    string e = infixError(clean); if (!e.empty()) return invalid(e);
    string rev = reverseAndSwap(clean), out;
    CharStack st;
    for (char c : rev) {
        if (isalnum(static_cast<unsigned char>(c))) out += c;
        else if (c == '(') { if (!st.push(c)) return OVERFLOW_RESULT; }
        else if (c == ')') {
            while (!st.isEmpty() && st.topValue() != '(') out += st.pop();
            st.pop();
        } else {
            while (!st.isEmpty() && isOperator(st.topValue()) &&
                   (precedence(st.topValue()) > precedence(c) ||
                    (precedence(st.topValue()) == precedence(c) && rightAssociative(c))))
                out += st.pop();
            if (!st.push(c)) return OVERFLOW_RESULT;
        }
    }
    while (!st.isEmpty()) out += st.pop();
    return string(out.rbegin(), out.rend());
}

string postfixToInfix(const string& input) {
    string s = cleanExpression(input);
    string e = postfixError(s); if (!e.empty()) return invalid(e);
    StringStack st;
    for (char c : s) {
        if (isalnum(static_cast<unsigned char>(c))) { if (!st.push(string(1, c))) return OVERFLOW_RESULT; }
        else {
            string b = st.pop(); string a = st.pop();
            if (!st.push("(" + a + c + b + ")")) return OVERFLOW_RESULT;
        }
    }
    return st.pop();
}

string postfixToPrefix(const string& input) {
    string s = cleanExpression(input);
    string e = postfixError(s); if (!e.empty()) return invalid(e);
    StringStack st;
    for (char c : s) {
        if (isalnum(static_cast<unsigned char>(c))) { if (!st.push(string(1, c))) return OVERFLOW_RESULT; }
        else {
            string b = st.pop(); string a = st.pop();
            if (!st.push(string(1, c) + a + b)) return OVERFLOW_RESULT;
        }
    }
    return st.pop();
}

string prefixToInfix(const string& input) {
    string x = cleanExpression(input);
    string e = prefixError(x); if (!e.empty()) return invalid(e);
    StringStack st;
    for (int i = (int)x.size() - 1; i >= 0; --i) {
        char c = x[i];
        if (isalnum(static_cast<unsigned char>(c))) { if (!st.push(string(1, c))) return OVERFLOW_RESULT; }
        else {
            string a = st.pop(); string b = st.pop();
            if (!st.push("(" + a + c + b + ")")) return OVERFLOW_RESULT;
        }
    }
    return st.pop();
}

string prefixToPostfix(const string& input) {
    string x = cleanExpression(input);
    string e = prefixError(x); if (!e.empty()) return invalid(e);
    StringStack st;
    for (int i = (int)x.size() - 1; i >= 0; --i) {
        char c = x[i];
        if (isalnum(static_cast<unsigned char>(c))) { if (!st.push(string(1, c))) return OVERFLOW_RESULT; }
        else {
            string a = st.pop(); string b = st.pop();
            if (!st.push(a + b + c)) return OVERFLOW_RESULT;
        }
    }
    return st.pop();
}


bool symbolsBalanced(const string& s, bool* overflow = nullptr) {
    if (overflow) *overflow = false;
    CharStack st;
    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') { if (!st.push(c)) { if (overflow) *overflow = true; return false; } }
        else if (c == ')' || c == ']' || c == '}') {
            if (st.isEmpty()) return false;
            char t = st.pop();
            if (!((t == '(' && c == ')') || (t == '[' && c == ']') || (t == '{' && c == '}'))) return false;
        }
    }
    return st.isEmpty();
}

string reverseStringUsingStack(const string& s) {
    CharStack st;
    for (char c : s) { if (!st.push(c)) return "(string too long for the stack)"; }
    string r; while (!st.isEmpty()) r += st.pop(); return r;
}

bool validNumber(const string& t) {
    size_t i = (!t.empty() && t[0] == '-') ? 1 : 0;
    int dots = 0, digits = 0;
    for (; i < t.size(); ++i) {
        if (t[i] == '.') ++dots;
        else if (isdigit(static_cast<unsigned char>(t[i]))) ++digits;
        else return false;
    }
    return digits > 0 && dots <= 1;
}

bool applyOperator(char op, double x, double b, double& r, string& err) {
    if (op == '/' && b == 0) { err = "Division by zero"; return false; }
    if (op == '+') r = x + b;
    else if (op == '-') r = x - b;
    else if (op == '*') r = x * b;
    else if (op == '/') r = x / b;
    else r = pow(x, b);
    if (!isfinite(r)) { err = "result is not a real number or is too large"; return false; }
    return true;
}

bool applyTop(DoubleStack& st, char op, string& err) {
    if (st.isEmpty()) { err = string("operator '") + op + "' is missing operands"; return false; }
    double b = st.pop();
    if (st.isEmpty()) { err = string("operator '") + op + "' is missing operands"; return false; }
    double a = st.pop();
    double r = 0;
    if (!applyOperator(op, a, b, r, err)) return false;
    if (!st.push(r)) { err = "stack overflow"; return false; }
    return true;
}

bool tokenizeInfix(const string& input, vector<string>& tok, string& err) {
    tok.clear();
    char lastChar = '\0'; bool spaceSince = false;
    for (char c : input) {
        if (isspace(static_cast<unsigned char>(c))) { spaceSince = true; continue; }
        bool numChar = isdigit(static_cast<unsigned char>(c)) || c == '.';
        bool lastNum = isdigit(static_cast<unsigned char>(lastChar)) || lastChar == '.';
        if (numChar && lastNum && spaceSince) { err = "missing operator between two numbers"; return false; }
        lastChar = c; spaceSince = false;
    }
    string s = cleanExpression(input);
    if (s.empty()) { err = "expression is empty"; return false; }
    bool expectOperand = true; int depth = 0; size_t i = 0;
    while (i < s.size()) {
        char c = s[i];
        bool neg = (c == '-' && expectOperand && i + 1 < s.size() &&
                    (isdigit(static_cast<unsigned char>(s[i + 1])) || s[i + 1] == '.'));
        if (isdigit(static_cast<unsigned char>(c)) || c == '.' || neg) {
            if (!expectOperand) { err = "missing operator between two numbers"; return false; }
            size_t j = i + (neg ? 1 : 0);
            while (j < s.size() && (isdigit(static_cast<unsigned char>(s[j])) || s[j] == '.')) ++j;
            string num = s.substr(i, j - i);
            if (!validNumber(num)) { err = "malformed number '" + num + "'"; return false; }
            if ((int)num.size() > MAX_NUMBER_LEN) { err = "number too long (max 15 characters)"; return false; }
            tok.push_back(num); expectOperand = false; i = j;
            continue;
        }
        if (c == '(') {
            if (!expectOperand) { err = "missing operator before '('"; return false; }
            ++depth; tok.push_back("(");
        } else if (c == ')') {
            if (expectOperand) { err = "missing operand before ')'"; return false; }
            if (--depth < 0) { err = "unbalanced ')'"; return false; }
            tok.push_back(")");
        } else if (isOperator(c)) {
            if (expectOperand) {
                err = (c == '-') ? "unary minus works only directly before a number (e.g. -5+8)"
                                 : string("operator '") + c + "' has no left operand";
                return false;
            }
            tok.push_back(string(1, c)); expectOperand = true;
        } else { err = badChar(c); return false; }
        ++i;
    }
    if (expectOperand) { err = "expression ends with an operator or '('"; return false; }
    if (depth != 0) { err = "unbalanced '('"; return false; }
    return true;
}

string infixToPostfixNumbers(const string& input) {
    vector<string> tok; string err;
    if (!tokenizeInfix(input, tok, err)) return invalid(err);
    string out; CharStack st;
    for (const string& t : tok) {
        if (validNumber(t)) { out += t + " "; continue; }
        char c = t[0];
        if (c == '(') { if (!st.push(c)) return OVERFLOW_RESULT; }
        else if (c == ')') {
            while (!st.isEmpty() && st.topValue() != '(') { out += st.pop(); out += ' '; }
            st.pop();
        } else {
            while (!st.isEmpty() && isOperator(st.topValue()) &&
                   (precedence(st.topValue()) > precedence(c) ||
                    (precedence(st.topValue()) == precedence(c) && !rightAssociative(c)))) {
                out += st.pop(); out += ' ';
            }
            if (!st.push(c)) return OVERFLOW_RESULT;
        }
    }
    while (!st.isEmpty()) { out += st.pop(); out += ' '; }
    return out;
}

// Postfix Evaluation
double evaluatePostfix(const string& s, bool& ok, string& err) {
    DoubleStack st; ok = false; err.clear();
    if (trim(s).empty()) { err = "expression is empty"; return 0; }
    if (s.find(' ') != string::npos || s.find('.') != string::npos) {
        stringstream ss(s); string tok;
        while (ss >> tok) {
            if (validNumber(tok)) {
                if ((int)tok.size() > MAX_NUMBER_LEN) { err = "number too long (max 15 characters)"; return 0; }
                if (!st.push(stod(tok))) { err = "stack overflow"; return 0; }
            } else if (tok.size() == 1 && isOperator(tok[0])) {
                if (!applyTop(st, tok[0], err)) return 0;
            } else { err = "invalid token '" + tok + "'"; return 0; }
        }
    } else {
        for (char c : s) {
            if (isdigit(static_cast<unsigned char>(c))) { if (!st.push(c - '0')) { err = "stack overflow"; return 0; } }
            else if (isOperator(c)) { if (!applyTop(st, c, err)) return 0; }
            else { err = badChar(c) + " (use spaces between multi-digit numbers)"; return 0; }
        }
    }
    if (st.isEmpty()) { err = "no value on the stack"; return 0; }
    double ans = st.pop();
    if (!st.isEmpty()) { err = "too many operands (missing operator)"; return 0; }
    ok = true;
    return ans;
}

double evaluateInfix(const string& input, bool& ok, string& err) {
    vector<string> tok; ok = false; err.clear();
    if (!tokenizeInfix(input, tok, err)) return 0;
    DoubleStack vals; CharStack ops;
    for (const string& t : tok) {
        if (validNumber(t)) { if (!vals.push(stod(t))) { err = "stack overflow"; return 0; } continue; }
        char c = t[0];
        if (c == '(') { if (!ops.push(c)) { err = "stack overflow"; return 0; } }
        else if (c == ')') {
            while (!ops.isEmpty() && ops.topValue() != '(') { if (!applyTop(vals, ops.pop(), err)) return 0; }
            ops.pop();
        } else {
            while (!ops.isEmpty() && isOperator(ops.topValue()) &&
                   (precedence(ops.topValue()) > precedence(c) ||
                    (precedence(ops.topValue()) == precedence(c) && !rightAssociative(c)))) {
                if (!applyTop(vals, ops.pop(), err)) return 0;
            }
            if (!ops.push(c)) { err = "stack overflow"; return 0; }
        }
    }
    while (!ops.isEmpty()) { if (!applyTop(vals, ops.pop(), err)) return 0; }
    if (vals.isEmpty()) { err = "no value on the stack"; return 0; }
    double ans = vals.pop();
    if (!vals.isEmpty()) { err = "malformed expression"; return 0; }
    ok = true;
    return ans;
}

// Array
class ParkingSystem {
    bool occupied[MAX_SLOTS];
    string slotVehicle[MAX_SLOTS];
    SinglyLinkedList active;        
    DoublyLinkedList history;       
    LinkedStringStack activities;
    ActionStack undoStack;          

    int findFreeSlot() const {
        for (int i = 0; i < MAX_SLOTS; ++i) if (!occupied[i]) return i;
        return -1;
    }
    void setSlot(const Vehicle& v) { occupied[v.slot - 1] = true; slotVehicle[v.slot - 1] = v.regNo; }
    void clearSlot(int slot) { if (slot >= 1 && slot <= MAX_SLOTS) { occupied[slot - 1] = false; slotVehicle[slot - 1] = ""; } }
   
    static double rateFor(const string& type) {
        string t = normalizeVehicleType(type);
        if (t == "Bike") return 50;
        if (t == "Van") return 150;
        return 100;
    }
    void copyActive(Vehicle arr[], int& n) const {
        n = 0; auto cur = active.getHead();
        while (cur && n < MAX_SLOTS) { arr[n++] = cur->data; cur = cur->next; }
    }
    
    static double calcFee(int hours, double rate, double fine, double discount, bool* clamped = nullptr) {
        string expr = "(" + to_string(hours) + "*" + to_string((int)rate) + ")+" +
                      to_string((int)fine) + "-" + to_string((int)discount);
        bool ok; string err;
        double r = evaluateInfix(expr, ok, err);
        if (!ok) r = hours * rate + fine - discount;
        if (clamped) *clamped = (r < 0);
        return r < 0 ? 0 : r;
    }
    
    static double overtimeFine(int hours) { return hours > 12 ? 100.0 * ((hours - 1) / 12) : 0; }

    
    bool inputNewVehicle(Vehicle& v) {
        if (active.count() >= MAX_SLOTS) { cout << "Parking is full.\n"; return false; }
        if (!readRegNo("Enter registration number (e.g. ABC-123): ", v.regNo)) return false;
        if (active.find(v.regNo)) { cout << "This vehicle is already parked.\n"; return false; }
        if (!readVehicleType(v.type)) return false;
        cout << "Entry hour (0-23): ";
        if (!readInt(v.entryHour) || v.entryHour < 0 || v.entryHour > 23) { cout << "Invalid hour.\n"; return false; }
        int f = findFreeSlot();
        if (f < 0) { cout << "No slot available.\n"; return false; }
        v.slot = f + 1; v.duration = 0; v.fee = 0;
        return true;
    }
    
    bool restoreToActive(Vehicle& v) {
        if (active.find(v.regNo)) { cout << "Cannot undo: " << v.regNo << " is already parked again.\n"; return false; }
        if (v.slot < 1 || v.slot > MAX_SLOTS || occupied[v.slot - 1]) {
            int f = findFreeSlot();
            if (f < 0) { cout << "Cannot undo: no free slot available.\n"; return false; }
            v.slot = f + 1;
        }
        v.duration = 0; v.fee = 0;
        active.AddToHead(v); setSlot(v);
        return true;
    }
public:
    ParkingSystem() { for (int i = 0; i < MAX_SLOTS; ++i) { occupied[i] = false; slotVehicle[i] = ""; } }

    void displaySlots() const {
        cout << "\nPARKING SLOT STATUS\n";
        for (int i = 0; i < MAX_SLOTS; ++i)
            cout << "P" << setw(2) << left << i + 1 << ": " << (occupied[i] ? "Occupied (" + slotVehicle[i] + ")" : "Available") << "\n";
        cout << "Available: "; int freeCount = 0; for (bool x : occupied) if (!x) ++freeCount;
        cout << freeCount << " / " << MAX_SLOTS << "\n";
    }

    void parkVehicle() {
        Vehicle v{};
        if (!inputNewVehicle(v)) return;
        active.AddToTail(v); setSlot(v);
        Action a{}; a.kind = 1; a.vehicle = v; undoStack.push(a);
        activities.push("Vehicle " + v.regNo + " parked in slot P" + to_string(v.slot));
        cout << "Vehicle parked successfully. Assigned slot: P" << v.slot << "\n";
    }

    void exitVehicle() {
        if (active.isEmpty()) { cout << "No vehicles are parked right now.\n"; return; }
        string key;
        if (!readRegNo("Enter vehicle registration number: ", key)) return;
        auto node = active.find(key);
        if (!node) { cout << "Vehicle not found in active parking.\n"; return; }
        Vehicle v = node->data;
        int exitHour, days;
        cout << "Enter exit hour (0-23): ";
        if (!readInt(exitHour) || exitHour < 0 || exitHour > 23) { cout << "Invalid hour.\n"; return; }
        cout << "Days after the entry day (0 = same day, 1 = next day, ...): ";
        if (!readInt(days) || days < 0 || days > 365) { cout << "Invalid number of days.\n"; return; }
        v.duration = days * 24 + exitHour - v.entryHour;
        if (v.duration < 0) { cout << "Exit time is before entry time. Check the hour/days entered.\n"; return; }
        if (v.duration == 0) v.duration = 1;             
        double fine = overtimeFine(v.duration);
        v.fee = calcFee(v.duration, rateFor(v.type), fine, 0);
        active.Remove(key); clearSlot(v.slot); history.AddToTail(v);
        Action a{}; a.kind = 2; a.vehicle = v; undoStack.push(a);
        activities.push("Vehicle " + v.regNo + " exited. Fee = Rs. " + to_string((int)v.fee));
        cout << "Duration: " << v.duration << " hour(s)";
        if (v.duration >= 24) cout << " (" << v.duration / 24 << " day(s) " << v.duration % 24 << " hour(s))";
        if (fine > 0) cout << "\nOvertime fine included: Rs. " << (int)fine;
        cout << fixed << setprecision(2) << "\nVehicle exited. Parking fee: Rs. " << v.fee << "\n";
    }

    // Linear Search
    void linearSearch() const {
        if (active.isEmpty()) { cout << "No vehicles are parked, nothing to search.\n"; return; }
        string key;
        if (!readRegNo("Enter registration number: ", key)) return;
        Vehicle a[MAX_SLOTS]; int n; copyActive(a, n);
        int checks = 0;
        for (int i = 0; i < n; ++i) {
            ++checks;
            if (a[i].regNo == key) {
                cout << "Found at array index " << i << ": " << a[i].regNo << ", Slot P" << a[i].slot << ", Type " << a[i].type << "\n";
                cout << "Comparisons: " << checks << " | Time complexity: O(n)\n"; return;
            }
        }
        cout << "Vehicle not found. Comparisons: " << checks << " | Time complexity: O(n)\n";
    }

    // Sorting
    static void insertionSortByReg(Vehicle a[], int n, int& cmp, int& sw) {
        for (int i = 1; i < n; ++i) {
            Vehicle key = a[i]; int j = i - 1;
            while (j >= 0) {
                ++cmp;
                if (a[j].regNo > key.regNo) { a[j + 1] = a[j]; ++sw; --j; }
                else break;
            }
            a[j + 1] = key;
        }
    }
    static void selectionSortByReg(Vehicle a[], int n, int& cmp, int& sw) {
        for (int i = 0; i < n - 1; ++i) {
            int m = i;
            for (int j = i + 1; j < n; ++j) { ++cmp; if (a[j].regNo < a[m].regNo) m = j; }
            if (m != i) { Vehicle t = a[i]; a[i] = a[m]; a[m] = t; ++sw; }
        }
    }
    static void bubbleSortByReg(Vehicle a[], int n, int& cmp, int& sw) {
        for (int i = 0; i < n - 1; ++i) {
            bool swapped = false;
            for (int j = 0; j < n - i - 1; ++j) {
                ++cmp;
                if (a[j].regNo > a[j + 1].regNo) { Vehicle t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; ++sw; swapped = true; }
            }
            if (!swapped) break;
        }
    }

    // Binary Search
    void binarySearch() const {
        if (active.isEmpty()) { cout << "No vehicles are parked, nothing to search.\n"; return; }
        string key;
        if (!readRegNo("Enter registration number: ", key)) return;
        Vehicle a[MAX_SLOTS]; int n; copyActive(a, n);
        int sortCmp = 0, sortShift = 0; insertionSortByReg(a, n, sortCmp, sortShift);
        int low = 0, high = n - 1, checks = 0, foundAt = -1;
        while (low <= high) {
            int mid = (low + high) / 2; ++checks;
            if (a[mid].regNo == key) { foundAt = mid; break; }
            if (a[mid].regNo < key) low = mid + 1; else high = mid - 1;
        }
        cout << "\nSTEP 1 - Sort the array first (insertion sort, n = " << n << ")\n";
        cout << "   Comparisons: " << sortCmp << " | Shifts: " << sortShift << " | Time complexity: O(n^2)\n";
        cout << "STEP 2 - Binary search on the sorted array\n";
        if (foundAt >= 0)
            cout << "   Found: " << a[foundAt].regNo << ", Slot P" << a[foundAt].slot << ", Type " << a[foundAt].type << "\n";
        else cout << "   Vehicle not found.\n";
        cout << "   Comparisons: " << checks << " | Time complexity: O(log n)\n";
        cout << "TOTAL for this menu option = sorting + searching = O(n^2) + O(log n) = O(n^2).\n";
        cout << "(Binary search alone is O(log n) only when the array is ALREADY sorted.)\n";
    }

    void sortingMenu() const {
        Vehicle a[MAX_SLOTS]; int n; copyActive(a, n);
        if (n == 0) { cout << "No active vehicles to sort.\n"; return; }
        int ch; cout << "1. Selection Sort\n2. Bubble Sort\n3. Insertion Sort\nChoice: ";
        if (!readInt(ch)) { cout << "Enter a number.\n"; return; }
        int cmp = 0, sw = 0;
        string name, best, avg, worst;
        if (ch == 1) { selectionSortByReg(a, n, cmp, sw); name = "Selection Sort"; best = "O(n^2)"; avg = "O(n^2)"; worst = "O(n^2)"; }
        else if (ch == 2) { bubbleSortByReg(a, n, cmp, sw); name = "Bubble Sort (with early exit)"; best = "O(n)"; avg = "O(n^2)"; worst = "O(n^2)"; }
        else if (ch == 3) { insertionSortByReg(a, n, cmp, sw); name = "Insertion Sort"; best = "O(n)"; avg = "O(n^2)"; worst = "O(n^2)"; }
        else { cout << "Invalid choice.\n"; return; }
        cout << "Sorted active vehicles (registration number):\n";
        for (int i = 0; i < n; ++i) cout << a[i].regNo << " | Slot P" << a[i].slot << " | " << a[i].type << "\n";
        cout << "\nAlgorithm: " << name << "  (n = " << n << ")\n";
        cout << "Comparisons made: " << cmp << " | Swaps/shifts made: " << sw << "\n";
        cout << "Time complexity -> Best: " << best << ", Average: " << avg << ", Worst: " << worst << "\n";
        cout << "Space complexity: O(1) (in-place)\n";
    }

    void showActive() const { active.traverse(); }
    void showHistory() const { history.displayForward(); }
    void showHistoryBackward() const { history.displayBackward(); }
    void showActivities() const { cout << "Recent activities (top first):\n"; activities.display(); }

    void undoLast() {
        if (undoStack.isEmpty()) { cout << "Nothing to undo.\n"; return; }
        Action a = undoStack.pop(); Vehicle v = a.vehicle;
        if (a.kind == 1) {
            auto node = active.find(v.regNo);
            if (!node) { cout << "Cannot undo: " << v.regNo << " is no longer in active parking.\n"; return; }
            int slot = node->data.slot;
            active.Remove(v.regNo);
            if (slot >= 1 && slotVehicle[slot - 1] == v.regNo) clearSlot(slot);
            activities.push("UNDO: parking entry of " + v.regNo);
            cout << "Last parking entry has been undone.\n";
        } else {
            if (!restoreToActive(v)) {
                if (!active.find(v.regNo)) undoStack.push(a);
                return;
            }
            if (a.kind == 2) history.RemoveLast(v.regNo);
            activities.push(string("UNDO: ") + (a.kind == 2 ? "exit" : "manual removal") + " of " + v.regNo);
            cout << "Last " << (a.kind == 2 ? "vehicle exit" : "manual removal")
                 << " has been undone; vehicle restored to slot P" << v.slot << ".\n";
        }
    }

    void linkedListOperations() {
        cout << "\nSINGLY LINKED LIST OPERATIONS (on the active vehicles)\n";
        cout << "1 AddToHead  2 AddToTail  3 AddAfter  4 AddBefore  5 AddSorted\n";
        cout << "6 Remove  7 RemoveAll  8 MoveToHead  9 MoveToTail  10 Traverse\nChoice: ";
        int ch;
        if (!readInt(ch) || ch < 1 || ch > 10) { cout << "Invalid choice.\n"; return; }
        if (ch == 10) { active.traverse(); return; }
        if (ch == 7) {
            if (active.isEmpty()) { cout << "The list is already empty.\n"; return; }
            active.RemoveAll();
            for (int i = 0; i < MAX_SLOTS; ++i) clearSlot(i + 1);
            undoStack.clear();  
            activities.push("RemoveAll: all active vehicles removed (undo history cleared)");
            cout << "All active nodes removed. (Parking slots cleared, undo history cleared.)\n"; return;
        }
        string key; bool result = false;
        if (ch >= 6) {   
            if (active.isEmpty()) { cout << "No active vehicles.\n"; return; }
            if (!readRegNo("Registration number: ", key)) return;
            if (ch == 6) {
                auto node = active.find(key);
                if (node) {
                    Vehicle v = node->data;
                    result = active.Remove(key);
                    if (result) {
                        clearSlot(v.slot);
                        Action a{}; a.kind = 3; a.vehicle = v; undoStack.push(a);   
                        activities.push("Linked-list removal: " + v.regNo);
                    }
                }
            } else if (ch == 8) result = active.MoveToHead(key);
            else result = active.MoveToTail(key);
            cout << (result ? "Operation completed.\n" : "Registration number not found.\n");
            return;
        }
        
        Vehicle v{};
        if (!inputNewVehicle(v)) return;
        if (ch == 3 || ch == 4) {
            if (!readRegNo(ch == 3 ? "Insert after registration number: " : "Insert before registration number: ", key)) return;
            result = (ch == 3) ? active.AddAfter(key, v) : active.AddBefore(key, v);
            if (!result) { cout << "Target not found. Nothing inserted.\n"; return; }
        } else if (ch == 1) active.AddToHead(v);
        else if (ch == 2) active.AddToTail(v);
        else active.AddSorted(v);
        setSlot(v);
        Action a{}; a.kind = 1; a.vehicle = v; undoStack.push(a);  
        activities.push("Linked-list insertion: " + v.regNo);
        cout << "Node inserted in slot P" << v.slot << ".\n";
    }

    void verifySync() const {
        bool ok = true; int listCount = 0, slotCount = 0;
        for (auto cur = active.getHead(); cur; cur = cur->next) {
            ++listCount; int s = cur->data.slot;
            if (s < 1 || s > MAX_SLOTS || !occupied[s - 1] || slotVehicle[s - 1] != cur->data.regNo) {
                ok = false; cout << "MISMATCH: list vehicle " << cur->data.regNo << " is not recorded in its slot.\n";
            }
        }
        for (int i = 0; i < MAX_SLOTS; ++i) {
            if (occupied[i]) {
                ++slotCount;
                if (!active.find(slotVehicle[i])) { ok = false; cout << "MISMATCH: slot P" << i + 1 << " holds " << slotVehicle[i] << " which is not in the list.\n"; }
            } else if (!slotVehicle[i].empty()) { ok = false; cout << "MISMATCH: free slot P" << i + 1 << " still has a registration.\n"; }
        }
        if (listCount != slotCount) ok = false;
        cout << "Active list: " << listCount << " vehicle(s) | Occupied slots: " << slotCount << "\n";
        cout << (ok ? "RESULT: linked list and slot array are fully synchronized.\n" : "RESULT: NOT synchronized!\n");
    }

    void doublyListDemo() {
        DoublyLinkedList work; work.copyFrom(history);
        cout << "\nNote: you are working on a PRACTICE COPY of the parking history.\n";
        cout << "Real history records are not changed by this menu.\n";
        int ch = -1;
        do {
            cout << "\nDOUBLY LINKED LIST FUNCTIONS (practice copy)\n";
            cout << "1 AddToHead  2 AddToTail  3 AddAfter  4 AddBefore  5 AddSorted\n";
            cout << "6 Remove  7 RemoveAll  8 MoveToHead  9 MoveToTail\n";
            cout << "10 DisplayForward  11 DisplayBackward  12 Reload copy from real history  0 Back\nChoice: ";
            if (!readInt(ch)) { cout << "Enter a number.\n"; ch = -1; continue; }
            if (ch == 0) break;
            if (ch == 10) { work.displayForward(); continue; }
            if (ch == 11) { work.displayBackward(); continue; }
            if (ch == 12) { work.copyFrom(history); cout << "Practice copy reloaded from the real history.\n"; continue; }
            if (ch == 7) { work.RemoveAll(); cout << "All records of the practice copy removed.\n"; continue; }
            string key;
            if (ch == 6 || ch == 8 || ch == 9) {
                if (!readRegNo("Registration number: ", key)) continue;
                bool ok = (ch == 6) ? work.Remove(key) : (ch == 8) ? work.MoveToHead(key) : work.MoveToTail(key);
                cout << (ok ? "Operation completed.\n" : "Record not found.\n");
                continue;
            }
            if (ch < 1 || ch > 5) { cout << "Invalid choice.\n"; continue; }

            Vehicle v{};
            if (!readRegNo("History record - registration number: ", v.regNo)) continue;
            if (work.contains(v.regNo)) { cout << "Error: a record with this registration number already exists in the copy.\n"; continue; }
            if (!readVehicleType(v.type)) continue;
            cout << "Slot used (1-" << MAX_SLOTS << "): ";
            if (!readInt(v.slot) || v.slot < 1 || v.slot > MAX_SLOTS) { cout << "Invalid slot.\n"; continue; }
            cout << "Parked hours (1-9999): ";
            if (!readInt(v.duration) || v.duration < 1 || v.duration > 9999) { cout << "Hours must be between 1 and 9999.\n"; continue; }
            v.entryHour = 0;
            v.fee = calcFee(v.duration, rateFor(v.type), overtimeFine(v.duration), 0);
            bool ok = true;
            if (ch == 3 || ch == 4) {
                if (!readRegNo(ch == 3 ? "Insert after registration number: " : "Insert before registration number: ", key)) continue;
                ok = (ch == 3) ? work.AddAfter(key, v) : work.AddBefore(key, v);
            } else if (ch == 1) work.AddToHead(v);
            else if (ch == 2) work.AddToTail(v);
            else work.AddSorted(v);
            cout << (ok ? "Record inserted in the practice copy.\n" : "Target record not found. Nothing inserted.\n");
        } while (ch != 0);
    }

    void expressionMenu() const {
        cout << "\nSTACK APPLICATIONS & EXPRESSION CONVERSION\n";
        cout << "1 Infix to Postfix\n2 Infix to Prefix\n3 Postfix to Infix\n4 Postfix to Prefix\n";
        cout << "5 Prefix to Infix\n6 Prefix to Postfix\n";
        cout << "  (1-6: SINGLE letter/digit operands, operators + - * / ^ and ( ). Example: A+B*(C-D))\n";
        cout << "7 Evaluate Postfix  (e.g. 342*+  or  12 3 + 4 *  or  -5 8 +)\n";
        cout << "8 Symbol Balancing\n9 String Reversal\n";
        cout << "10 Solve Infix expression  (multi-digit, decimals, brackets, e.g. -5+8*(2.5+1))\n";
        cout << "11 Infix -> Postfix -> Solve  (shows both steps)\n";
        cout << "  (10-11: a '-' works as negative sign only directly before a number)\nChoice: ";
        int ch;
        if (!readInt(ch)) { cout << "Enter a number.\n"; return; }
        if (ch < 1 || ch > 11) { cout << "Invalid choice.\n"; return; }
        string s; cout << "Enter expression/string: "; readLine(s);
        if (ch != 9 && trim(s).empty()) { cout << "Error: input cannot be empty.\n"; return; }
        if (s.size() > 200) { cout << "Error: input is too long (max 200 characters).\n"; return; }
        bool ok; string err;
        auto show = [](const string& label, const string& r) {
            if (r.rfind("Invalid", 0) == 0) cout << r << "\n"; else cout << label << r << "\n";
        };
        switch (ch) {
            case 1: show("Postfix: ", infixToPostfix(s)); break;
            case 2: show("Prefix: ", infixToPrefix(s)); break;
            case 3: show("Infix: ", postfixToInfix(s)); break;
            case 4: show("Prefix: ", postfixToPrefix(s)); break;
            case 5: show("Infix: ", prefixToInfix(s)); break;
            case 6: show("Postfix: ", prefixToPostfix(s)); break;
            case 7: {
                double ans = evaluatePostfix(s, ok, err);
                if (ok) cout << "Result: " << fmtNum(ans) << "\n"; else cout << "Cannot evaluate: " << err << "\n";
                break; }
            case 8: {
                bool of; bool bal = symbolsBalanced(s, &of);
                if (of) cout << "Cannot check: too many open brackets for the stack.\n";
                else cout << (bal ? "Symbols are balanced.\n" : "Symbols are NOT balanced.\n");
                break; }
            case 9: cout << "Reversed: " << reverseStringUsingStack(s) << "\n"; break;
            case 10: {
                double ans = evaluateInfix(s, ok, err);
                if (ok) cout << "Result: " << fmtNum(ans) << "\n"; else cout << "Cannot evaluate: " << err << "\n";
                break; }
            case 11: {
                string p = infixToPostfixNumbers(s);
                if (p.rfind("Invalid", 0) == 0) { cout << p << "\n"; break; }
                cout << "Postfix: " << p << "\n";
                double ans = evaluatePostfix(p, ok, err);
                if (ok) cout << "Result: " << fmtNum(ans) << "\n"; else cout << "Cannot evaluate: " << err << "\n";
                break; }
            default: break;
        }
    }

    void stackDemo() const {
        cout << "\nSTACK IMPLEMENTATION DEMO\n1 Array stack operations\n2 Linked-list stack operations\nChoice: ";
        int ch;
        if (!readInt(ch)) { cout << "Enter a number.\n"; return; }
        if (ch == 1) {
            StringStack st; int op;
            do {
                cout << "1 Push 2 Pop 3 isEmpty 4 isFull 5 topValue 6 Display 0 Back: ";
                if (!readInt(op)) { cout << "Enter a number.\n"; op = -1; continue; }
                if (op == 1) { string x; cout << "Value: "; if (readWord(x) && st.push(x)) cout << "Pushed.\n"; }
                else if (op == 2) { if (st.isEmpty()) cout << "Stack empty.\n"; else cout << "Popped: " << st.pop() << "\n"; }
                else if (op == 3) cout << (st.isEmpty() ? "true" : "false") << "\n";
                else if (op == 4) cout << (st.isFull() ? "true" : "false") << "\n";
                else if (op == 5) cout << (st.isEmpty() ? "Stack empty" : st.topValue()) << "\n";
                else if (op == 6) st.displayTopFirst();
                else if (op != 0) cout << "Invalid choice.\n";
            } while (op != 0);
        } else if (ch == 2) {
            LinkedStringStack st; int op;
            do {
                cout << "1 Push 2 Pop 3 isEmpty 4 isFull 5 topValue 6 Display 0 Back: ";
                if (!readInt(op)) { cout << "Enter a number.\n"; op = -1; continue; }
                if (op == 1) { string x; cout << "Value: "; if (readWord(x) && st.push(x)) cout << "Pushed.\n"; }
                else if (op == 2) { if (st.isEmpty()) cout << "Stack empty.\n"; else cout << "Popped: " << st.pop() << "\n"; }
                else if (op == 3) cout << (st.isEmpty() ? "true" : "false") << "\n";
                else if (op == 4) cout << (st.isFull() ? "true (memory permitting)" : "false") << "\n";
                else if (op == 5) cout << (st.isEmpty() ? "Stack empty" : st.topValue()) << "\n";
                else if (op == 6) st.display();
                else if (op != 0) cout << "Invalid choice.\n";
            } while (op != 0);
        } else cout << "Invalid choice.\n";
    }

    void feeCalculator() const {
        string type; int hours, fine, discount;
        if (!readVehicleType(type)) return;
        cout << "Parking duration in hours (1-9999): ";
        if (!readInt(hours) || hours < 1 || hours > 9999) { cout << "Hours must be between 1 and 9999.\n"; return; }
        cout << "Fine in Rs. (0 if none, max 100000): ";
        if (!readInt(fine) || fine < 0 || fine > 100000) { cout << "Invalid fine.\n"; return; }
        cout << "Discount in Rs. (0 if none, max 100000): ";
        if (!readInt(discount) || discount < 0 || discount > 100000) { cout << "Invalid discount.\n"; return; }
        string expr = "(" + to_string(hours) + "*" + to_string((int)rateFor(type)) + ")+" + to_string(fine) + "-" + to_string(discount);
        cout << "Infix expression : " << expr << "\n";
        cout << "Postfix form     : " << infixToPostfixNumbers(expr) << "\n";
        bool clamped; double feeValue = calcFee(hours, rateFor(type), fine, discount, &clamped);
        if (clamped) cout << "Note: the discount is larger than the charges, so the fee is set to Rs. 0 (never negative).\n";
        cout << fixed << setprecision(2) << "Total fee (solved using stack): Rs. " << feeValue << "\n";
    }

    void syllabusMapping() const {
        cout << "\nSYLLABUS TOPICS USED IN THIS PROJECT\n";
        cout << "--------------------------------------------------------------\n";
        cout << "Array & memory representation : slot arrays (menu 1), vehicle arrays for\n";
        cout << "                                sorting/searching, array-based stacks\n";
        cout << "Linear search (+ complexity)  : menu 4  -> O(n), on a temporary array\n";
        cout << "Binary search (+ complexity)  : menu 5  -> sort O(n^2) + search O(log n), shown separately\n";
        cout << "Selection/Bubble/Insertion    : menu 6  -> comparisons, swaps, best/avg/worst\n";
        cout << "Array vs Linked list          : menu 18 (table + live sizeof values)\n";
        cout << "Singly vs Doubly linked list  : menu 19 (table + live sizeof values)\n";
        cout << "Singly list traversal         : menu 7 and menu 12 -> option 10\n";
        cout << "AddToHead / AddToTail         : menu 2 (AddToTail), menu 12 -> options 1, 2\n";
        cout << "AddAfter/AddBefore/AddSorted  : menu 12 -> options 3, 4, 5\n";
        cout << "Remove/RemoveAll              : menu 3 (exit), menu 12 -> options 6, 7\n";
        cout << "MoveToHead / MoveToTail       : menu 12 -> options 8, 9\n";
        cout << "Doubly linked list            : menus 8, 9 (real history), menu 16 (all functions,\n";
        cout << "                                on a practice copy)\n";
        cout << "Stack: push/pop/isEmpty/      : menu 13 (array and linked list), menu 11 (undo),\n";
        cout << "       isFull/topValue          menu 10 (recent activities)\n";
        cout << "Stack array vs linked list    : menu 13\n";
        cout << "String reversal               : menu 14 -> option 9\n";
        cout << "Symbol balancing              : menu 14 -> option 8\n";
        cout << "Infix/Postfix/Prefix (6 conv.): menu 14 -> options 1 to 6 (with validation)\n";
        cout << "Solving with numbers          : menu 14 -> options 7, 10, 11; menus 3 and 15 (fee)\n";
        cout << "Undo (stack of actions)       : menu 11 (park, exit, manual insert/remove)\n";
        cout << "Array/list synchronization    : menu 20\n";
        cout << "--------------------------------------------------------------\n";
    }
};

void compareArrayVsLinkedList() {
    cout << "\nARRAY vs LINKED LIST\n";
    cout << "======================================================================\n";
    cout << "1. MEMORY ALLOCATION\n";
    cout << "   Array       : one contiguous block, size fixed at compile time\n";
    cout << "                 (project: occupied[" << MAX_SLOTS << "], slotVehicle[" << MAX_SLOTS << "], stacks[" << MAX_STACK << "])\n";
    cout << "   Linked list : separate nodes created at run time with new and\n";
    cout << "                 released with delete (project: active vehicles, history)\n";
    cout << "2. SIZE\n";
    cout << "   Array       : fixed, must be decided in advance (MAX_SLOTS = " << MAX_SLOTS << ")\n";
    cout << "   Linked list : dynamic, grows and shrinks one node at a time\n";
    cout << "3. INSERTION AND DELETION\n";
    cout << "   Array       : elements must be shifted -> O(n)\n";
    cout << "                 (insertion sort shifts elements to make room)\n";
    cout << "   Linked list : only pointers change -> O(1) at head/tail, no shifting\n";
    cout << "                 (reaching a middle position still needs O(n) traversal)\n";
    cout << "4. ACCESSING ELEMENTS\n";
    cout << "   Array       : direct (random) access by index, a[i] is O(1);\n";
    cout << "                 binary search is possible on a sorted array\n";
    cout << "   Linked list : sequential only, must start from head -> O(n);\n";
    cout << "                 binary search is not practical\n";
    cout << "5. MEMORY USAGE\n";
    cout << "   Array       : no pointer overhead, but unused slots waste memory\n";
    cout << "   Linked list : extra pointer(s) in every node, but no wasted capacity\n";
    cout << "   Live sizes  : sizeof(Vehicle) = " << sizeof(Vehicle) << " bytes (one array element)\n";
    cout << "                 singly list node = " << SinglyLinkedList::nodeSize() << " bytes (Vehicle + next pointer)\n";
    cout << "6. ADVANTAGES AND DISADVANTAGES\n";
    cout << "   Array       (+) fast indexing, simple, binary search possible\n";
    cout << "               (-) fixed size, costly insertion/deletion, wasted memory\n";
    cout << "   Linked list (+) flexible size, fast insertion/deletion, no wasted memory\n";
    cout << "               (-) slow access/search, extra memory for pointers\n";
    cout << "======================================================================\n";
    cout << "WHERE USED IN THIS PROJECT\n";
    cout << "   Arrays       : parking slots, linear/binary search, sorting, array stacks\n";
    cout << "   Linked lists : active vehicles (singly), parking history (doubly)\n";
}

void compareSinglyVsDoubly() {
    size_t s = SinglyLinkedList::nodeSize(), d = DoublyLinkedList::nodeSize();
    cout << "\nSINGLY vs DOUBLY LINKED LIST\n";
    cout << "======================================================================\n";
    cout << "1. POINTERS PER NODE\n";
    cout << "   Singly : one pointer -> next\n";
    cout << "   Doubly : two pointers -> prev and next\n";
    cout << "2. TRAVERSAL\n";
    cout << "   Singly : forward only (head to tail)           -> menu 7\n";
    cout << "   Doubly : forward AND backward (head <-> tail)  -> menus 8 and 9\n";
    cout << "3. MEMORY (live sizes on this computer)\n";
    cout << "   Singly node = " << s << " bytes | Doubly node = " << d << " bytes\n";
    cout << "   Difference  = " << (d - s) << " bytes per node (one extra pointer)\n";
    cout << "4. INSERTION AND DELETION\n";
    cout << "   Singly : the previous node must be found by walking from head\n";
    cout << "            (needed by Remove, AddBefore, MoveToTail)\n";
    cout << "   Doubly : every node knows its previous node, so it can be\n";
    cout << "            unlinked directly once it has been found\n";
    cout << "5. ADVANTAGES AND DISADVANTAGES\n";
    cout << "   Singly (+) less memory, simpler code\n";
    cout << "          (-) forward traversal only, no direct access to previous node\n";
    cout << "   Doubly (+) two-way traversal, easier deletion, can start from tail\n";
    cout << "          (-) more memory per node, more pointers to update\n";
    cout << "======================================================================\n";
    cout << "WHERE USED IN THIS PROJECT\n";
    cout << "   Singly : active vehicles (menus 2, 3, 7, 12)\n";
    cout << "   Doubly : parking history (menus 8, 9, 16)\n";
}

int main() {
    ParkingSystem system;
    int choice;
    do {
        cout << "\n============================================\n";
        cout << "       SMART PARKING MANAGEMENT SYSTEM\n";
        cout << "============================================\n";
        cout << "1. Display parking slots\n";
        cout << "2. Park a new vehicle\n";
        cout << "3. Exit a vehicle / Calculate fee\n";
        cout << "4. Linear search vehicle\n";
        cout << "5. Binary search vehicle\n";
        cout << "6. Sorting algorithms\n";
        cout << "7. Display active vehicles\n";
        cout << "8. View parking history (forward)\n";
        cout << "9. View parking history (backward)\n";
        cout << "10. Recent activities (Stack)\n";
        cout << "11. Undo last operation\n";
        cout << "12. Singly linked-list functions\n";
        cout << "13. Stack using array / linked list\n";
        cout << "14. Stack applications & expression conversions\n";
        cout << "15. Parking fee calculator\n";
        cout << "16. Doubly linked-list functions (practice copy of history)\n";
        cout << "17. Syllabus topics used (where each topic is used)\n";
        cout << "18. Compare: Array vs Linked List\n";
        cout << "19. Compare: Singly vs Doubly Linked List\n";
        cout << "20. Verify: linked list and slot array are synchronized\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        if (!readInt(choice)) { cout << "Enter a number.\n"; choice = -1; continue; }
        switch (choice) {
            case 1: system.displaySlots(); break;
            case 2: system.parkVehicle(); break;
            case 3: system.exitVehicle(); break;
            case 4: system.linearSearch(); break;
            case 5: system.binarySearch(); break;
            case 6: system.sortingMenu(); break;
            case 7: system.showActive(); break;
            case 8: system.showHistory(); break;
            case 9: system.showHistoryBackward(); break;
            case 10: system.showActivities(); break;
            case 11: system.undoLast(); break;
            case 12: system.linkedListOperations(); break;
            case 13: system.stackDemo(); break;
            case 14: system.expressionMenu(); break;
            case 15: system.feeCalculator(); break;
            case 16: system.doublyListDemo(); break;
            case 17: system.syllabusMapping(); break;
            case 18: compareArrayVsLinkedList(); break;
            case 19: compareSinglyVsDoubly(); break;
            case 20: system.verifySync(); break;
            case 0: cout << "Thank you for using Smart Parking Management System.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);
    return 0;
}
