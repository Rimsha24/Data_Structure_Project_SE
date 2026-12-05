 #include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <ctime>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
#define MAX 100
#define MAXP 6
#define MAXJ 40

// MODULE: Console Helpers | DSA: none (display only)
void setColor(int c) {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
#else
    int a[16] = { 0, 0, 0, 0, 0, 0, 33, 0, 0, 94, 92, 96, 91, 95, 93, 97 };
    cout << "\033[" << a[c] << "m";
#endif
}
void resetColor() { setColor(7); }
int playerColor(int id) {
    int colors[MAXP] = { 14, 11, 13, 9, 15, 6 };
    return colors[id];
}
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void pauseScreen() {
    cout << "\n  Press Enter to continue...";
    cin.ignore(1000, '\n');
    cin.get();
}
int getNumber() {
    int x;
    while (!(cin >> x)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  Please enter a number: ";
    }
    return x;
}
void printDice(int d) {
    string face[7][3] = {
        {"", "", ""},
        {"       ", "   o   ", "       "},
        {" o     ", "       ", "     o "},
        {" o     ", "   o   ", "     o "},
        {" o   o ", "       ", " o   o "},
        {" o   o ", "   o   ", " o   o "},
        {" o   o ", " o   o ", " o   o "}
    };
    setColor(15);
    cout << "     +-------+" << endl;
    for (int i = 0; i < 3; i++) cout << "     |" << face[d][i] << "|" << endl;
    cout << "     +-------+" << endl;
    resetColor();
}
void printTitle() {
    setColor(14); cout << "  ==================== ";
    setColor(10); cout << "SNAKES";
    setColor(15); cout << " & ";
    setColor(12); cout << "LADDERS";
    setColor(14); cout << " ====================" << endl;
    resetColor();
}

// MODULE: Undo History | DSA: Stack (array based, LIFO)
class Stack {
    int arr[MAX], top;
public:
    Stack() { top = -1; }
    void push(int v) {
        if (top == MAX - 1) {
            for (int i = 0; i < top; i++) arr[i] = arr[i + 1];
            arr[top] = v;
        }
        else arr[++top] = v;
    }
    int pop() { return top == -1 ? -1 : arr[top--]; }
    int peek() { return arr[top]; }
    bool isEmpty() { return top == -1; }
    void clear() { top = -1; }
};

// MODULE: Turn Order | DSA: Circular Queue (array based, FIFO)
class Queue {
    int arr[MAXP], front, count;
public:
    Queue() { front = 0; count = 0; }
    void enqueue(int v) {
        if (count == MAXP) return;
        arr[(front + count) % MAXP] = v;
        count++;
    }
    int dequeue() {
        if (count == 0) return -1;
        int v = arr[front];
        front = (front + 1) % MAXP;
        count--;
        return v;
    }
    int peekFront() { return arr[front]; }
    int size() { return count; }
    void clear() { front = 0; count = 0; }
};

// MODULE: Players | DSA: Singly Linked List (insert at start/end, delete, linear search)
class Player {
public:
    string name;
    int id, pos, moves, snakes, ladders, undos;
    char token;
    Player* next;
    Player(string n, int i) {
        name = n; id = i; token = 'A' + i;
        pos = moves = snakes = ladders = 0;
        undos = 2;
        next = NULL;
    }
};
class PlayerList {
    Player* head;
    int count;
public:
    PlayerList() { head = NULL; count = 0; }
    ~PlayerList() {
        while (head != NULL) {
            Player* t = head;
            head = head->next;
            delete t;
        }
    }
    int size() { return count; }
    Player* getHead() { return head; }
    Player* searchByName(string n) {
        for (Player* t = head; t != NULL; t = t->next)
            if (t->name == n) return t;
        return NULL;
    }
    Player* searchById(int id) {
        for (Player* t = head; t != NULL; t = t->next)
            if (t->id == id) return t;
        return NULL;
    }
    void insert(string n, bool atStart) {
        if (count == MAXP) {
            cout << "  Only " << MAXP << " players are allowed." << endl;
            return;
        }
        if (searchByName(n) != NULL) {
            cout << "  This name is already taken." << endl;
            return;
        }
        int id = 0;
        while (searchById(id) != NULL) id++;
        Player* p = new Player(n, id);
        if (atStart || head == NULL) {
            p->next = head;
            head = p;
        }
        else {
            Player* t = head;
            while (t->next != NULL) t = t->next;
            t->next = p;
        }
        count++;
        cout << "  " << n << " joined the game with token " << p->token << endl;
    }
    bool deleteByName(string n) {
        Player* cur = head;
        Player* prev = NULL;
        while (cur != NULL && cur->name != n) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == NULL) return false;
        if (prev == NULL) head = cur->next;
        else prev->next = cur->next;
        delete cur;
        count--;
        return true;
    }
    void resetAll() {
        for (Player* t = head; t != NULL; t = t->next) {
            t->pos = t->moves = t->snakes = t->ladders = 0;
            t->undos = 2;
        }
    }
    void printTokensAt(int sq, int width) {
        int used = 0;
        for (Player* t = head; t != NULL; t = t->next)
            if (t->pos == sq) {
                setColor(playerColor(t->id));
                cout << t->token;
                used++;
            }
        resetColor();
        for (int i = used; i < width; i++) cout << ' ';
    }
    void printScoreLine() {
        cout << "  ";
        for (Player* t = head; t != NULL; t = t->next) {
            setColor(playerColor(t->id));
            cout << t->token << " " << t->name << ": " << t->pos << "   ";
        }
        resetColor();
        cout << endl;
    }
    void display() {
        if (head == NULL) {
            cout << "  No players yet." << endl;
            return;
        }
        for (Player* t = head; t != NULL; t = t->next) {
            setColor(playerColor(t->id));
            cout << "  Token " << t->token << "  -  " << t->name << endl;
        }
        resetColor();
    }
};

// MODULE: Game Log | DSA: Doubly Linked List (forward and backward traversal)
class LogNode {
public:
    string name;
    int dice, from, to, event;
    LogNode* prev;
    LogNode* next;
    LogNode(string n, int d, int f, int t, int e) {
        name = n; dice = d; from = f; to = t; event = e;
        prev = next = NULL;
    }
};
class LogList {
    LogNode* head;
    LogNode* tail;
public:
    LogList() { head = tail = NULL; }
    ~LogList() { clear(); }
    bool isEmpty() { return head == NULL; }
    void add(string n, int d, int f, int t, int e) {
        LogNode* p = new LogNode(n, d, f, t, e);
        if (head == NULL) head = tail = p;
        else {
            tail->next = p;
            p->prev = tail;
            tail = p;
        }
    }
    void deleteLast() {
        if (tail == NULL) return;
        LogNode* t = tail;
        tail = tail->prev;
        if (tail != NULL) tail->next = NULL;
        else head = NULL;
        delete t;
    }
    void clear() {
        while (head != NULL) {
            LogNode* t = head;
            head = head->next;
            delete t;
        }
        tail = NULL;
    }
    void printNode(LogNode* p) {
        if (p->event == 4) {
            setColor(13);
            cout << "  UNDO: " << p->name << " goes back to square " << p->to << endl;
            resetColor();
            return;
        }
        cout << "  " << p->name << " rolled " << p->dice << ": " << p->from << " -> " << p->to;
        if (p->event == 1) { setColor(10); cout << "  (LADDER)"; }
        if (p->event == 2) { setColor(12); cout << "  (SNAKE)"; }
        if (p->event == 3) cout << "  (needs exact roll, stays)";
        resetColor();
        cout << endl;
    }
    void displayForward() {
        if (head == NULL) cout << "  (log is empty)" << endl;
        for (LogNode* t = head; t != NULL; t = t->next) printNode(t);
    }
    void displayBackward() {
        if (tail == NULL) cout << "  (log is empty)" << endl;
        for (LogNode* t = tail; t != NULL; t = t->prev) printNode(t);
    }
    void displayLast(int last) {
        if (tail == NULL) {
            cout << "  (no moves yet)" << endl;
            return;
        }
        LogNode* t = tail;
        for (int k = 1; t->prev != NULL && k < last; k++) t = t->prev;
        for (; t != NULL; t = t->next) printNode(t);
    }
};

// MODULE: Board | DSA: Sorted Array (insertion, deletion, binary search)
class Board {
    int startSq[MAXJ], endSq[MAXJ], n;
    int squareAt(int r, int c) { return r % 2 == 0 ? r * 10 + c + 1 : r * 10 + (9 - c) + 1; }
public:
    Board() { n = 0; loadDefault(); }
    int getEnd(int index) { return endSq[index]; }
    int binarySearch(int x) {
        int low = 0, high = n - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (startSq[mid] == x) return mid;
            if (startSq[mid] < x) low = mid + 1;
            else high = mid - 1;
        }
        return -1;
    }
    bool insertJump(int f, int t) {
        if (f < 2 || f > 99 || t < 1 || t > 100 || f == t) {
            cout << "  Start must be 2-99, end must be 1-100, and they must differ." << endl;
            return false;
        }
        if (n == MAXJ) {
            cout << "  The board is full." << endl;
            return false;
        }
        bool clash = binarySearch(f) != -1 || binarySearch(t) != -1;
        for (int i = 0; i < n; i++)
            if (endSq[i] == f) clash = true;
        if (clash) {
            cout << "  This square is already used by another snake/ladder." << endl;
            return false;
        }
        int i = n - 1;
        while (i >= 0 && startSq[i] > f) {
            startSq[i + 1] = startSq[i];
            endSq[i + 1] = endSq[i];
            i--;
        }
        startSq[i + 1] = f;
        endSq[i + 1] = t;
        n++;
        return true;
    }
    bool deleteJump(int f) {
        int index = binarySearch(f);
        if (index == -1) return false;
        for (int i = index; i < n - 1; i++) {
            startSq[i] = startSq[i + 1];
            endSq[i] = endSq[i + 1];
        }
        n--;
        return true;
    }
    void loadDefault() {
        int d[16][2] = {
            {2,23}, {8,34}, {20,77}, {32,68}, {41,79}, {74,88}, {82,100}, {85,95},
            {29,9}, {38,15}, {47,5}, {53,33}, {62,37}, {86,54}, {92,70}, {97,25}
        };
        for (int i = 0; i < 16; i++) insertJump(d[i][0], d[i][1]);
    }
    void showList() {
        if (n == 0) cout << "  There are no snakes or ladders." << endl;
        for (int i = 0; i < n; i++) {
            bool ladder = endSq[i] > startSq[i];
            cout << "  " << setw(3) << startSq[i] << " -> " << setw(3) << endSq[i] << "   ";
            setColor(ladder ? 10 : 12);
            cout << (ladder ? "Ladder" : "Snake") << endl;
            resetColor();
        }
    }
    void draw(PlayerList& pl) {
        string line = "  +------+------+------+------+------+------+------+------+------+------+";
        cout << line << endl;
        for (int r = 9; r >= 0; r--) {
            cout << "  |";
            for (int c = 0; c < 10; c++) {
                int sq = squareAt(r, c), idx = binarySearch(sq);
                char mark = ' ';
                if (idx != -1) {
                    mark = endSq[idx] > sq ? 'L' : 'S';
                    setColor(mark == 'L' ? 10 : 12);
                }
                else if (sq == 100) setColor(14);
                cout << setw(3) << sq << mark << "  ";
                resetColor();
                cout << "|";
            }
            cout << endl << "  |";
            for (int c = 0; c < 10; c++) {
                cout << " ";
                pl.printTokensAt(squareAt(r, c), 5);
                cout << "|";
            }
            cout << endl;
        }
        cout << line << endl;
    }
};

// MODULE: Live Standings Sort | DSA: Bubble Sort (descending by position)
void bubbleSortByPos(int id[], int pos[], int size) {
    for (int i = 0; i < size - 1; i++)
        for (int j = 0; j < size - i - 1; j++)
            if (pos[j] < pos[j + 1]) {
                swap(pos[j], pos[j + 1]);
                swap(id[j], id[j + 1]);
            }
}

// MODULE: Final Ranking Sort | DSA: Selection Sort (position, then fewer moves)
void selectionSortFinal(int id[], int pos[], int moves[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int best = i;
        for (int j = i + 1; j < size; j++)
            if (pos[j] > pos[best] || (pos[j] == pos[best] && moves[j] < moves[best]))
                best = j;
        swap(pos[i], pos[best]);
        swap(id[i], id[best]);
        swap(moves[i], moves[best]);
    }
}

// MODULE: Game Engine | DSA: uses Queue, Stack, Linked Lists, Sorted Array together
class Game {
    Board board;
    PlayerList players;
    Queue turns;
    Stack whoStack, posStack, evStack;
    LogList log;
    int fillArrays(int id[], int pos[], int moves[]) {
        int n = 0;
        for (Player* t = players.getHead(); t != NULL; t = t->next, n++) {
            id[n] = t->id;
            pos[n] = t->pos;
            moves[n] = t->moves;
        }
        return n;
    }
    void printTable(int id[], int size) {
        string line = "  +------+-------+--------------+------+-------+---------+--------+";
        cout << line << endl;
        cout << "  | Rank | Token | Name         | Pos  | Moves | Ladders | Snakes |" << endl;
        cout << line << endl;
        for (int i = 0; i < size; i++) {
            Player* p = players.searchById(id[i]);
            setColor(playerColor(p->id));
            cout << "  | " << setw(4) << i + 1 << " | " << setw(5) << p->token << " | "
                << left << setw(12) << p->name << right << " | "
                << setw(4) << p->pos << " | " << setw(5) << p->moves << " | "
                << setw(7) << p->ladders << " | " << setw(6) << p->snakes << " |" << endl;
            resetColor();
        }
        cout << line << endl;
    }
    void showStandings() {
        int id[MAXP], pos[MAXP], moves[MAXP];
        int size = fillArrays(id, pos, moves);
        bubbleSortByPos(id, pos, size);
        cout << "\n  --- Live Standings ---" << endl;
        printTable(id, size);
    }
    bool undoMove(int inHandId) {
        if (whoStack.isEmpty()) {
            cout << "  There is no move to undo." << endl;
            return false;
        }
        Player* p = players.searchById(whoStack.peek());
        if (p->undos == 0) {
            cout << "  " << p->name << " has no undos left." << endl;
            return false;
        }
        int id = whoStack.pop(), oldPos = posStack.pop(), ev = evStack.pop();
        if (ev == 1) p->ladders--;
        if (ev == 2) p->snakes--;
        p->pos = oldPos;
        p->moves--;
        p->undos--;
        log.deleteLast();
        log.add(p->name, 0, 0, oldPos, 4);
        setColor(13);
        cout << "  UNDO done! " << p->name << " will play again (undos left: " << p->undos << ")" << endl;
        resetColor();
        turns.enqueue(inHandId);
        while (turns.peekFront() != id) turns.enqueue(turns.dequeue());
        return true;
    }
    void showScreen(Player* cur) {
        clearScreen();
        printTitle();
        cout << "  ";
        setColor(10); cout << "L = ladder (go up)"; resetColor();
        cout << "    ";
        setColor(12); cout << "S = snake (go down)"; resetColor();
        cout << "    h = full list of jumps" << endl;
        board.draw(players);
        players.printScoreLine();
        log.displayLast(2);
        cout << "  ";
        setColor(playerColor(cur->id));
        cout << ">>> " << cur->name << " (" << cur->token << ") - your turn! You are on square " << cur->pos << endl;
        resetColor();
    }
    int roll(Player* cur) {
        int dice = rand() % 6 + 1, old = cur->pos, landed = old, ev = 0;
        cur->moves++;
        if (old + dice <= 100) {
            landed = old + dice;
            int idx = board.binarySearch(landed);
            if (idx != -1) {
                int dest = board.getEnd(idx);
                ev = dest > landed ? 1 : 2;
                if (ev == 1) cur->ladders++;
                else cur->snakes++;
                landed = dest;
            }
        }
        else ev = 3;
        cur->pos = landed;
        whoStack.push(cur->id);
        posStack.push(old);
        evStack.push(ev);
        log.add(cur->name, dice, old, landed, ev);
        cout << "\n  " << cur->name << " rolled a " << dice << "!" << endl;
        printDice(dice);
        cout << "  Square " << old << " -> square " << (old + dice <= 100 ? old + dice : old) << endl;
        if (ev == 1) { setColor(10); cout << "  LADDER! You climb up to square " << landed << "!" << endl; }
        if (ev == 2) { setColor(12); cout << "  SNAKE! You slide down to square " << landed << "!" << endl; }
        if (ev == 3) cout << "  You need an exact roll to reach 100. You stay on square " << old << "." << endl;
        resetColor();
        return landed;
    }
    void play() {
        if (players.size() < 2) {
            cout << "  At least 2 players are needed (use menu option 1)." << endl;
            return;
        }
        players.resetAll();
        turns.clear();
        whoStack.clear();
        posStack.clear();
        evStack.clear();
        log.clear();
        for (Player* t = players.getHead(); t != NULL; t = t->next) turns.enqueue(t->id);
        int winnerId = -1;
        while (winnerId == -1) {
            if (turns.size() == 1) {
                winnerId = turns.peekFront();
                cout << "\n  Everyone else left the game, so " << players.searchById(winnerId)->name << " wins!" << endl;
                break;
            }
            int curId = turns.dequeue();
            Player* cur = players.searchById(curId);
            showScreen(cur);
            bool done = false;
            while (!done) {
                char cmd;
                cout << "  [r] Roll dice  [u] Undo  [s] Standings  [l] Log  [h] Jumps  [q] Quit : ";
                cin >> cmd;
                if (cin.fail()) exit(0);
                cmd = tolower(cmd);
                if (cmd == 'r') {
                    if (roll(cur) == 100) winnerId = curId;
                    else turns.enqueue(curId);
                    done = true;
                    if (winnerId == -1) pauseScreen();
                }
                else if (cmd == 'u') {
                    if (undoMove(curId)) {
                        done = true;
                        pauseScreen();
                    }
                }
                else if (cmd == 's') showStandings();
                else if (cmd == 'l') {
                    cout << "\n  --- Last 8 moves ---" << endl;
                    log.displayLast(8);
                }
                else if (cmd == 'h') {
                    cout << "\n  --- Snakes and Ladders ---" << endl;
                    board.showList();
                }
                else if (cmd == 'q') {
                    string nm = cur->name;
                    whoStack.clear();
                    posStack.clear();
                    evStack.clear();
                    players.deleteByName(nm);
                    cout << "  " << nm << " left the game." << endl;
                    done = true;
                    pauseScreen();
                }
                else cout << "  Unknown command." << endl;
            }
        }
        clearScreen();
        printTitle();
        board.draw(players);
        Player* w = players.searchById(winnerId);
        setColor(14);
        cout << "\n  **************************************************" << endl;
        cout << "    CONGRATULATIONS " << w->name << " (" << w->token << ")! YOU WON THE GAME!" << endl;
        cout << "  **************************************************\n" << endl;
        resetColor();
        int id[MAXP], pos[MAXP], moves[MAXP];
        int size = fillArrays(id, pos, moves);
        selectionSortFinal(id, pos, moves, size);
        cout << "  --- Final Ranking ---" << endl;
        printTable(id, size);
        cout << endl;
    }
public:
    void run() {
        int choice = -1;
        while (choice != 0) {
            cout << endl;
            printTitle();
            cout << "  +------------------------------------------------------+" << endl;
            cout << "  |  1. Add a player          (linked list insertion)    |" << endl;
            cout << "  |  2. Remove a player       (linked list deletion)     |" << endl;
            cout << "  |  3. Search a player       (linear search)            |" << endl;
            cout << "  |  4. Show all players                                 |" << endl;
            cout << "  |  5. Add snake/ladder      (array insertion)          |" << endl;
            cout << "  |  6. Remove snake/ladder   (array deletion)           |" << endl;
            cout << "  |  7. Snakes & ladders list (+ binary search)          |" << endl;
            cout << "  |  8. START THE GAME                                   |" << endl;
            cout << "  |  9. View game log         (doubly linked list)       |" << endl;
            cout << "  |  0. Exit                                             |" << endl;
            cout << "  +------------------------------------------------------+" << endl;
            cout << "  Your choice: ";
            choice = getNumber();
            string name;
            if (choice == 1) {
                cout << "  Player name (one word): ";
                cin >> name;
                cout << "  1 = add at the start of the list, 2 = add at the end: ";
                players.insert(name, getNumber() == 1);
            }
            else if (choice == 2) {
                cout << "  Name of the player to remove: ";
                cin >> name;
                cout << (players.deleteByName(name) ? "  Player removed." : "  Player not found.") << endl;
            }
            else if (choice == 3) {
                cout << "  Player name: ";
                cin >> name;
                Player* p = players.searchByName(name);
                if (p == NULL) cout << "  Player not found." << endl;
                else cout << "  Found! Token " << p->token << ", position " << p->pos << endl;
            }
            else if (choice == 4) players.display();
            else if (choice == 5) {
                cout << "  Start square (2-99): ";
                int f = getNumber();
                cout << "  End square (1-100): ";
                int t = getNumber();
                if (board.insertJump(f, t)) cout << (t > f ? "  Ladder added." : "  Snake added.") << endl;
            }
            else if (choice == 6) {
                cout << "  Start square of the jump to remove: ";
                int f = getNumber();
                cout << (board.deleteJump(f) ? "  Removed." : "  There is nothing on this square.") << endl;
            }
            else if (choice == 7) {
                board.showList();
                cout << "  Search a square? (1-100, 0 = skip): ";
                int sq = getNumber();
                int idx = sq == 0 ? -1 : board.binarySearch(sq);
                if (sq != 0 && idx == -1) cout << "  Square " << sq << " has nothing on it." << endl;
                else if (idx != -1)
                    cout << "  Square " << sq << " has a " << (board.getEnd(idx) > sq ? "ladder to " : "snake to ") << board.getEnd(idx) << endl;
            }
            else if (choice == 8) play();
            else if (choice == 9) {
                if (log.isEmpty()) cout << "  No game has been played yet." << endl;
                else {
                    cout << "  1 = oldest to newest (forward), 2 = newest to oldest (backward): ";
                    if (getNumber() == 1) log.displayForward();
                    else log.displayBackward();
                }
            }
            else if (choice == 0) cout << "  Goodbye!" << endl;
            else cout << "  Invalid choice." << endl;
        }
    }
};
int main() {
    srand(time(NULL));
    Game g;
    g.run();
    return 0;
}
