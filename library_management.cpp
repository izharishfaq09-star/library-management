#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>
#include <iomanip>
#include <cctype>
#include <limits>

using namespace std;
string today() {
    time_t now = time(nullptr);
    tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    ostringstream out;
    out << put_time(&local, "%Y-%m-%d");
    return out.str();
}

string lowerText(const string& s) {
    string result = s;
    for (size_t i = 0; i < result.size(); ++i)
        result[i] = static_cast<char>(tolower(static_cast<unsigned char>(result[i])));
    return result;
}

bool parseInt(const string& s, int& value) {
    stringstream ss(s);
    char extra;
    return (ss >> value) && !(ss >> extra);
}

string getField(const string& line, int wanted) {
    string value;
    stringstream ss(line);
    for (int i = 0; i <= wanted; ++i) {
        if (!getline(ss, value, '|')) return "";
    }
    return value;
}

bool validDate(const string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') return false;
    for (int i = 0; i < 10; ++i)
        if (i != 4 && i != 7 && !isdigit(static_cast<unsigned char>(d[i]))) return false;
    int y = stoi(d.substr(0, 4));
    int m = stoi(d.substr(5, 2));
    int day = stoi(d.substr(8, 2));
    if (y < 1900 || m < 1 || m > 12) return false;
    int daysInMonth[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool leap = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
    if (leap) daysInMonth[1] = 29;
    return day >= 1 && day <= daysInMonth[m - 1];
}

string readLine(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        int value;
        if (parseInt(line, value)) return value;
        cout << "Invalid integer. Please try again.\n";
    }
}

string readSafeText(const string& prompt, bool allowEmpty = false) {
    while (true) {
        string value = readLine(prompt);
        if ((!allowEmpty && value.empty()) || value.find('|') != string::npos) {
            cout << "Value cannot be empty or contain the | character. Try again.\n";
        } else return value;
    }
}

string readDueDate() {
    while (true) {
        string d = readSafeText("Due date (YYYY-MM-DD): ");
        if (validDate(d) && d >= today()) return d;
        cout << "Invalid date. Enter a valid date not earlier than today.\n";
    }
}
struct Book {
    int id;
    string title, author, category, publication;
    bool available;
};

struct Student {
    int id;
    string name, contact;
};

struct Transaction {
    int id, bookId, studentId;
    string issueDate, dueDate, returnDate;
    bool active;
};

struct Reservation {
    int bookId, studentId;
};

// ============================================================
// Singly linked lists for primary record storage
// ============================================================
template<class T>
struct ListNode {
    T value;
    ListNode* next;
    explicit ListNode(const T& v) : value(v), next(nullptr) {}
};

class BookList {
    ListNode<Book>* head = nullptr;
public:
    BookList() = default;
    ~BookList() { clear(); }
    BookList(const BookList&) = delete;
    BookList& operator=(const BookList&) = delete;

    void clear() {
        while (head) { ListNode<Book>* n = head; head = head->next; delete n; }
    }
    Book* findLinear(int id) {
        for (ListNode<Book>* p = head; p; p = p->next)
            if (p->value.id == id) return &p->value;
        return nullptr;
    }
    bool add(const Book& b) {
        if (findLinear(b.id)) return false;
        ListNode<Book>* n = new ListNode<Book>(b); n->next = head; head = n; return true;
    }
    bool remove(int id) {
        ListNode<Book>* p = head; ListNode<Book>* prev = nullptr;
        while (p) {
            if (p->value.id == id) {
                if (prev) prev->next = p->next; else head = p->next;
                delete p; return true;
            }
            prev = p; p = p->next;
        }
        return false;
    }
    ListNode<Book>* first() const { return head; }
    int size() const { int n = 0; for (auto* p = head; p; p = p->next) ++n; return n; }
    static void print(const Book& b) {
        cout << "ID: " << b.id << " | Title: " << b.title << " | Author: " << b.author
             << " | Category: " << b.category << " | Publication: " << b.publication
             << " | Status: " << (b.available ? "Available" : "Issued") << '\n';
    }
    void display() const {
        if (!head) { cout << "No books found.\n"; return; }
        for (auto* p = head; p; p = p->next) print(p->value);
    }
};

class StudentList {
    ListNode<Student>* head = nullptr;
public:
    StudentList() = default;
    ~StudentList() { clear(); }
    StudentList(const StudentList&) = delete;
    StudentList& operator=(const StudentList&) = delete;
    void clear() {
        while (head) { ListNode<Student>* n = head; head = head->next; delete n; }
    }
    Student* findLinear(int id) {
        for (ListNode<Student>* p = head; p; p = p->next)
            if (p->value.id == id) return &p->value;
        return nullptr;
    }
    bool add(const Student& s) {
        if (findLinear(s.id)) return false;
        ListNode<Student>* n = new ListNode<Student>(s); n->next = head; head = n; return true;
    }
    bool remove(int id) {
        ListNode<Student>* p = head; ListNode<Student>* prev = nullptr;
        while (p) {
            if (p->value.id == id) {
                if (prev) prev->next = p->next; else head = p->next;
                delete p; return true;
            }
            prev = p; p = p->next;
        }
        return false;
    }
    ListNode<Student>* first() const { return head; }
    int size() const { int n = 0; for (auto* p = head; p; p = p->next) ++n; return n; }
    static void print(const Student& s) {
        cout << "ID: " << s.id << " | Name: " << s.name << " | Contact: " << s.contact << '\n';
    }
    void display() const {
        if (!head) { cout << "No students found.\n"; return; }
        for (auto* p = head; p; p = p->next) print(p->value);
    }
};

class TransactionList {
    ListNode<Transaction>* head = nullptr;
    int nextId = 1;
public:
    TransactionList() = default;
    ~TransactionList() { clear(); }
    TransactionList(const TransactionList&) = delete;
    TransactionList& operator=(const TransactionList&) = delete;
    void clear() {
        while (head) { ListNode<Transaction>* n = head; head = head->next; delete n; }
        nextId = 1;
    }
    int add(int bid, int sid, const string& due) {
        Transaction t{nextId++, bid, sid, today(), due, "-", true};
        ListNode<Transaction>* n = new ListNode<Transaction>(t); n->next = head; head = n;
        return t.id;
    }
    void loadOne(const Transaction& t) {
        ListNode<Transaction>* n = new ListNode<Transaction>(t); n->next = head; head = n;
        if (t.id >= nextId) nextId = t.id + 1;
    }
    Transaction* activeForBook(int bid) {
        for (auto* p = head; p; p = p->next)
            if (p->value.bookId == bid && p->value.active) return &p->value;
        return nullptr;
    }
    bool returnBook(int bid) {
        Transaction* t = activeForBook(bid);
        if (!t) return false;
        t->active = false; t->returnDate = today(); return true;
    }
    bool studentHasActive(int sid) const {
        for (auto* p = head; p; p = p->next)
            if (p->value.studentId == sid && p->value.active) return true;
        return false;
    }
    bool hasBookHistory(int bid) const {
        for (auto* p = head; p; p = p->next) if (p->value.bookId == bid) return true;
        return false;
    }
    ListNode<Transaction>* first() const { return head; }
    int size() const { int n = 0; for (auto* p = head; p; p = p->next) ++n; return n; }
    void display() const {
        if (!head) { cout << "No transactions found.\n"; return; }
        for (auto* p = head; p; p = p->next) {
            const Transaction& t = p->value;
            cout << "Transaction: " << t.id << " | Book: " << t.bookId
                 << " | Student: " << t.studentId << " | Issue: " << t.issueDate
                 << " | Due: " << t.dueDate << " | Return: " << t.returnDate
                 << " | Status: " << (t.active ? "Active" : "Returned") << '\n';
        }
    }
};
template<class T>
class HashTable {
    struct Node {
        int key; T* record; Node* next;
        Node(int k, T* r) : key(k), record(r), next(nullptr) {}
    };
    Node** buckets;
    int bucketCount;
    int hashFunction(int key) const {
        long long x = key;
        if (x < 0) x = -x;
        return static_cast<int>(x % bucketCount);
    }
public:
    explicit HashTable(int n = 101) : bucketCount(n > 0 ? n : 101) {
        buckets = new Node*[bucketCount]();
    }
    ~HashTable() { clear(); delete[] buckets; }
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    void clear() {
        for (int i = 0; i < bucketCount; ++i) {
            while (buckets[i]) { Node* n = buckets[i]; buckets[i] = n->next; delete n; }
        }
    }
    bool insert(int key, T* record) {
        int h = hashFunction(key);
        for (Node* p = buckets[h]; p; p = p->next) {
            if (p->key == key) { p->record = record; return true; }
        }
        Node* n = new Node(key, record); n->next = buckets[h]; buckets[h] = n; return true;
    }
    T* search(int key) const {
        int h = hashFunction(key);
        for (Node* p = buckets[h]; p; p = p->next)
            if (p->key == key) return p->record;
        return nullptr;
    }
    bool erase(int key) {
        int h = hashFunction(key); Node* p = buckets[h]; Node* prev = nullptr;
        while (p) {
            if (p->key == key) {
                if (prev) prev->next = p->next; else buckets[h] = p->next;
                delete p; return true;
            }
            prev = p; p = p->next;
        }
        return false;
    }
};
class TitleTree {
    struct Node {
        string key; int id; Node* left; Node* right;
        Node(const string& k, int i) : key(k), id(i), left(nullptr), right(nullptr) {}
    };
    Node* root = nullptr;
    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
    bool eraseNode(Node*& n, const string& key, int id) {
        if (!n) return false;
        if (key < n->key || (key == n->key && id < n->id)) return eraseNode(n->left, key, id);
        if (key > n->key || (key == n->key && id > n->id)) return eraseNode(n->right, key, id);
        if (!n->left) { Node* old = n; n = n->right; delete old; }
        else if (!n->right) { Node* old = n; n = n->left; delete old; }
        else {
            Node* successor = n->right;
            while (successor->left) successor = successor->left;
            n->key = successor->key; n->id = successor->id;
            eraseNode(n->right, successor->key, successor->id);
        }
        return true;
    }
    void inOrder(Node* n, const HashTable<Book>& index) const {
        if (!n) return;
        inOrder(n->left, index);
        Book* b = index.search(n->id);
        if (b) BookList::print(*b);
        inOrder(n->right, index);
    }
    void searchAll(Node* n, const string& key, const HashTable<Book>& index, int& found) const {
        if (!n) return;
        if (key <= n->key) searchAll(n->left, key, index, found);
        if (key == n->key) {
            Book* b = index.search(n->id);
            if (b) { BookList::print(*b); ++found; }
        }
        if (key >= n->key) searchAll(n->right, key, index, found);
    }
public:
    TitleTree() = default;
    ~TitleTree() { destroy(root); }
    TitleTree(const TitleTree&) = delete;
    TitleTree& operator=(const TitleTree&) = delete;
    void clear() { destroy(root); root = nullptr; }
    void insert(const string& title, int id) {
        string key = lowerText(title); Node** p = &root;
        while (*p) {
            if (key < (*p)->key || (key == (*p)->key && id < (*p)->id)) p = &(*p)->left;
            else if (key > (*p)->key || (key == (*p)->key && id > (*p)->id)) p = &(*p)->right;
            else return;
        }
        *p = new Node(key, id);
    }
    bool remove(const string& title, int id) { return eraseNode(root, lowerText(title), id); }
    void display(const HashTable<Book>& index) const {
        if (!root) cout << "No books indexed.\n"; else inOrder(root, index);
    }
    void search(const string& title, const HashTable<Book>& index) const {
        int found = 0; searchAll(root, lowerText(title), index, found);
        if (!found) cout << "Book title not found.\n";
    }
};

class ReservationQueue {
    struct Node { Reservation value; Node* next; Node(const Reservation& r) : value(r), next(nullptr) {} };
    Node* frontNode = nullptr; Node* rearNode = nullptr;
public:
    ReservationQueue() = default;
    ~ReservationQueue() { clear(); }
    ReservationQueue(const ReservationQueue&) = delete;
    ReservationQueue& operator=(const ReservationQueue&) = delete;
    void clear() {
        while (frontNode) { Node* n = frontNode; frontNode = frontNode->next; delete n; }
        rearNode = nullptr;
    }
    bool contains(int bid, int sid) const {
        for (Node* p = frontNode; p; p = p->next)
            if (p->value.bookId == bid && p->value.studentId == sid) return true;
        return false;
    }
    bool studentHasReservation(int sid) const {
        for (Node* p = frontNode; p; p = p->next) if (p->value.studentId == sid) return true;
        return false;
    }
    void enqueue(int bid, int sid) {
        Node* n = new Node(Reservation{bid, sid});
        if (rearNode) rearNode->next = n; else frontNode = n;
        rearNode = n;
    }
    bool takeForBook(int bid, Reservation& out) {
        Node* p = frontNode; Node* prev = nullptr;
        while (p) {
            if (p->value.bookId == bid) {
                out = p->value;
                if (prev) prev->next = p->next; else frontNode = p->next;
                if (rearNode == p) rearNode = prev;
                delete p; return true;
            }
            prev = p; p = p->next;
        }
        return false;
    }
    bool removeStudent(int sid) {
        bool removed = false; Node* p = frontNode; Node* prev = nullptr;
        while (p) {
            Node* next = p->next;
            if (p->value.studentId == sid) {
                if (prev) prev->next = next; else frontNode = next;
                if (rearNode == p) rearNode = prev;
                delete p; removed = true;
            } else prev = p;
            p = next;
        }
        return removed;
    }
    bool removeBook(int bid) {
        bool removed = false; Node* p = frontNode; Node* prev = nullptr;
        while (p) {
            Node* next = p->next;
            if (p->value.bookId == bid) {
                if (prev) prev->next = next; else frontNode = next;
                if (rearNode == p) rearNode = prev;
                delete p; removed = true;
            } else prev = p;
            p = next;
        }
        return removed;
    }
    Node* first() const { return frontNode; }
    void display() const {
        if (!frontNode) { cout << "No reservations.\n"; return; }
        int position = 1;
        for (Node* p = frontNode; p; p = p->next)
            cout << position++ << ". Book " << p->value.bookId << " reserved by student " << p->value.studentId << '\n';
    }
};

class ActionStack {
    struct Node { string value; Node* next; Node(const string& s) : value(s), next(nullptr) {} };
    Node* topNode = nullptr;
public:
    ActionStack() = default;
    ~ActionStack() { clear(); }
    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;
    void clear() { while (topNode) { Node* n = topNode; topNode = topNode->next; delete n; } }
    void push(const string& s) { Node* n = new Node(s); n->next = topNode; topNode = n; }
    Node* top() const { return topNode; }
    void display() const {
        if (!topNode) { cout << "No recent actions.\n"; return; }
        int n = 1; for (Node* p = topNode; p; p = p->next) cout << n++ << ". " << p->value << '\n';
    }
};
// ============================================================
// Manual Merge Sort helpers: books, students, transactions
// ============================================================
int compareBooks(const Book* a, const Book* b, int mode) {
    string x, y;
    if (mode == 1) { x = lowerText(a->author); y = lowerText(b->author); }
    else { x = lowerText(a->title); y = lowerText(b->title); }
    if (x < y) return -1;
    if (x > y) return 1;
    return a->id < b->id ? -1 : (a->id > b->id ? 1 : 0);
}
void mergeBookArray(Book** a, Book** tmp, int l, int m, int r, int mode) {
    int i = l, j = m, k = l;
    while (i < m && j < r) tmp[k++] = (compareBooks(a[i], a[j], mode) <= 0) ? a[i++] : a[j++];
    while (i < m) tmp[k++] = a[i++];
    while (j < r) tmp[k++] = a[j++];
    for (i = l; i < r; ++i) a[i] = tmp[i];
}
void mergeSortBooksRec(Book** a, Book** tmp, int l, int r, int mode) {
    if (r - l < 2) return;
    int m = l + (r - l) / 2;
    mergeSortBooksRec(a, tmp, l, m, mode); mergeSortBooksRec(a, tmp, m, r, mode);
    mergeBookArray(a, tmp, l, m, r, mode);
}
void sortAndShowBooks(BookList& books, int mode) {
    int n = books.size(); if (!n) { cout << "No books to sort.\n"; return; }
    Book** a = new Book*[n]; Book** tmp = new Book*[n]; int i = 0;
    for (auto* p = books.first(); p; p = p->next) a[i++] = &p->value;
    mergeSortBooksRec(a, tmp, 0, n, mode);
    for (i = 0; i < n; ++i) BookList::print(*a[i]);
    delete[] a; delete[] tmp;
}

void mergeStudentArray(Student** a, Student** tmp, int l, int m, int r) {
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        string x = lowerText(a[i]->name), y = lowerText(a[j]->name);
        if (x <= y) tmp[k++] = a[i++]; else tmp[k++] = a[j++];
    }
    while (i < m) tmp[k++] = a[i++];
    while (j < r) tmp[k++] = a[j++];
    for (i = l; i < r; ++i) a[i] = tmp[i];
}
void mergeSortStudentsRec(Student** a, Student** tmp, int l, int r) {
    if (r - l < 2) return;
    int m = l + (r - l) / 2;
    mergeSortStudentsRec(a, tmp, l, m); mergeSortStudentsRec(a, tmp, m, r);
    mergeStudentArray(a, tmp, l, m, r);
}
void sortAndShowStudents(StudentList& students) {
    int n = students.size(); if (!n) { cout << "No students to sort.\n"; return; }
    Student** a = new Student*[n]; Student** tmp = new Student*[n]; int i = 0;
    for (auto* p = students.first(); p; p = p->next) a[i++] = &p->value;
    mergeSortStudentsRec(a, tmp, 0, n);
    for (i = 0; i < n; ++i) StudentList::print(*a[i]);
    delete[] a; delete[] tmp;
}

void mergeTransactionArray(Transaction** a, Transaction** tmp, int l, int m, int r) {
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        if (a[i]->issueDate <= a[j]->issueDate) tmp[k++] = a[i++]; else tmp[k++] = a[j++];
    }
    while (i < m) tmp[k++] = a[i++];
    while (j < r) tmp[k++] = a[j++];
    for (i = l; i < r; ++i) a[i] = tmp[i];
}
void mergeSortTransactionsRec(Transaction** a, Transaction** tmp, int l, int r) {
    if (r - l < 2) return;
    int m = l + (r - l) / 2;
    mergeSortTransactionsRec(a, tmp, l, m); mergeSortTransactionsRec(a, tmp, m, r);
    mergeTransactionArray(a, tmp, l, m, r);
}
void sortAndShowTransactions(TransactionList& transactions) {
    int n = transactions.size(); if (!n) { cout << "No transactions to sort.\n"; return; }
    Transaction** a = new Transaction*[n]; Transaction** tmp = new Transaction*[n]; int i = 0;
    for (auto* p = transactions.first(); p; p = p->next) a[i++] = &p->value;
    mergeSortTransactionsRec(a, tmp, 0, n);
    for (i = 0; i < n; ++i) {
        Transaction& t = *a[i];
        cout << "Transaction: " << t.id << " | Book: " << t.bookId << " | Student: " << t.studentId
             << " | Issue: " << t.issueDate << " | Due: " << t.dueDate << " | Return: " << t.returnDate
             << " | " << (t.active ? "Active" : "Returned") << '\n';
    }
    delete[] a; delete[] tmp;
}

// Manual insertion sort followed by binary search on book IDs.
void binarySearchBook(BookList& books, int id) {
    int n = books.size(); if (!n) { cout << "No books found.\n"; return; }
    Book** a = new Book*[n]; int i = 0;
    for (auto* p = books.first(); p; p = p->next) a[i++] = &p->value;
    for (i = 1; i < n; ++i) {
        Book* current = a[i]; int j = i - 1;
        while (j >= 0 && a[j]->id > current->id) { a[j + 1] = a[j]; --j; }
        a[j + 1] = current;
    }
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (a[mid]->id == id) { BookList::print(*a[mid]); delete[] a; return; }
        if (a[mid]->id < id) left = mid + 1; else right = mid - 1;
    }
    cout << "Book not found.\n"; delete[] a;
}

// ============================================================
// Library controller, file persistence, and menu
// ============================================================
class Library {
    BookList books;
    StudentList students;
    TransactionList transactions;
    HashTable<Book> bookIndex;
    HashTable<Student> studentIndex;
    TitleTree titleIndex;
    ReservationQueue reservations;
    ActionStack actions;

    bool save() const {
        ofstream bf("books.txt"), sf("students.txt"), tf("transactions.txt"), rf("reservations.txt"), af("actions.txt");
        if (!bf || !sf || !tf || !rf || !af) return false;
        for (auto* p = books.first(); p; p = p->next) {
            const Book& b = p->value;
            bf << b.id << '|' << b.title << '|' << b.author << '|' << b.category << '|' << b.publication << '|' << (b.available ? 1 : 0) << '\n';
        }
        for (auto* p = students.first(); p; p = p->next) {
            const Student& s = p->value; sf << s.id << '|' << s.name << '|' << s.contact << '\n';
        }
        for (auto* p = transactions.first(); p; p = p->next) {
            const Transaction& t = p->value;
            tf << t.id << '|' << t.bookId << '|' << t.studentId << '|' << t.issueDate << '|' << t.dueDate << '|' << t.returnDate << '|' << (t.active ? 1 : 0) << '\n';
        }
        for (auto* p = reservations.first(); p; p = p->next)
            rf << p->value.bookId << '|' << p->value.studentId << '\n';
        for (auto* p = actions.top(); p; p = p->next) af << p->value << '\n';
        return bf.good() && sf.good() && tf.good() && rf.good() && af.good();
    }

    void rebuildIndexes() {
        bookIndex.clear(); studentIndex.clear(); titleIndex.clear();
        for (auto* p = books.first(); p; p = p->next) {
            bookIndex.insert(p->value.id, &p->value);
            titleIndex.insert(p->value.title, p->value.id);
        }
        for (auto* p = students.first(); p; p = p->next) studentIndex.insert(p->value.id, &p->value);
    }

    void load() {
        string line;
        ifstream bf("books.txt");
        while (getline(bf, line)) {
            Book b{};
            if (!parseInt(getField(line, 0), b.id) || getField(line, 1).empty()) continue;
            b.title = getField(line, 1); b.author = getField(line, 2); b.category = getField(line, 3);
            b.publication = getField(line, 4); b.available = getField(line, 5) != "0";
            books.add(b);
        }
        ifstream sf("students.txt");
        while (getline(sf, line)) {
            Student s{}; if (!parseInt(getField(line, 0), s.id) || getField(line, 1).empty()) continue;
            s.name = getField(line, 1); s.contact = getField(line, 2); students.add(s);
        }
        ifstream tf("transactions.txt");
        while (getline(tf, line)) {
            Transaction t{};
            if (!parseInt(getField(line, 0), t.id) || !parseInt(getField(line, 1), t.bookId) || !parseInt(getField(line, 2), t.studentId)) continue;
            t.issueDate = getField(line, 3); t.dueDate = getField(line, 4); t.returnDate = getField(line, 5); t.active = getField(line, 6) == "1";
            transactions.loadOne(t);
        }
        rebuildIndexes();
        ifstream rf("reservations.txt");
        while (getline(rf, line)) {
            int bid, sid;
            if (parseInt(getField(line, 0), bid) && parseInt(getField(line, 1), sid) && bookIndex.search(bid) && studentIndex.search(sid))
                reservations.enqueue(bid, sid);
        }
        ifstream af("actions.txt");
    
        string* lines = nullptr; int count = 0, capacity = 0;
        while (getline(af, line)) {
            if (count == capacity) {
                int newCapacity = capacity == 0 ? 8 : capacity * 2;
                string* bigger = new string[newCapacity];
                for (int i = 0; i < count; ++i) bigger[i] = lines[i];
                delete[] lines; lines = bigger; capacity = newCapacity;
            }
            lines[count++] = line;
        }
        for (int i = count - 1; i >= 0; --i) actions.push(lines[i]);
        delete[] lines;
    }

    bool hasActiveTransactionForStudentAndBook(int sid, int bid) {
        for (auto* p = transactions.first(); p; p = p->next)
            if (p->value.studentId == sid && p->value.bookId == bid && p->value.active) return true;
        return false;
    }
    public:
    Library() { load(); }

    void addBook() {
        int id = readInt("Book ID: ");
        if (id <= 0 || bookIndex.search(id)) { cout << "ID must be positive and unique.\n"; return; }
        Book b{}; b.id = id;
        b.title = readSafeText("Title: "); b.author = readSafeText("Author: ");
        b.category = readSafeText("Category: "); b.publication = readSafeText("Publication details: "); b.available = true;
        if (!books.add(b)) { cout << "Could not add book.\n"; return; }
        Book* stored = books.findLinear(id); bookIndex.insert(id, stored); titleIndex.insert(b.title, id);
        actions.push("Added book " + to_string(id)); save(); cout << "Book added successfully.\n";
    }

    void addStudent() {
        int id = readInt("Student ID: ");
        if (id <= 0 || studentIndex.search(id)) { cout << "ID must be positive and unique.\n"; return; }
        Student s{}; s.id = id; s.name = readSafeText("Student name: "); s.contact = readSafeText("Contact: ");
        if (!students.add(s)) { cout << "Could not add student.\n"; return; }
        studentIndex.insert(id, students.findLinear(id)); actions.push("Added student " + to_string(id)); save();
        cout << "Student added successfully.\n";
    }

    void updateBook() {
        int id = readInt("Book ID to update: "); Book* b = bookIndex.search(id);
        if (!b) { cout << "Book not found.\n"; return; }
        string v = readLine("New title (Enter keeps current): ");
        if (!v.empty()) {
            if (v.find('|') != string::npos) { cout << "| is not allowed. Update cancelled.\n"; return; }
            titleIndex.remove(b->title, id); b->title = v; titleIndex.insert(b->title, id);
        }
        v = readLine("New author (Enter keeps current): "); if (!v.empty() && v.find('|') == string::npos) b->author = v;
        v = readLine("New category (Enter keeps current): "); if (!v.empty() && v.find('|') == string::npos) b->category = v;
        v = readLine("New publication details (Enter keeps current): "); if (!v.empty() && v.find('|') == string::npos) b->publication = v;
        actions.push("Updated book " + to_string(id)); save(); cout << "Book updated.\n";
    }

    void updateStudent() {
        int id = readInt("Student ID to update: "); Student* s = studentIndex.search(id);
        if (!s) { cout << "Student not found.\n"; return; }
        string v = readLine("New name (Enter keeps current): ");
        if (!v.empty() && v.find('|') == string::npos) s->name = v;
        v = readLine("New contact (Enter keeps current): ");
        if (!v.empty() && v.find('|') == string::npos) s->contact = v;
        actions.push("Updated student " + to_string(id)); save(); cout << "Student updated.\n";
    }

    void removeBook() {
        int id = readInt("Book ID to remove: "); Book* b = bookIndex.search(id);
        if (!b) { cout << "Book not found.\n"; return; }
        if (!b->available) { cout << "Return the book before deleting it.\n"; return; }
        if (reservations.removeBook(id)) cout << "Related reservations removed.\n";
        titleIndex.remove(b->title, id); bookIndex.erase(id); books.remove(id);
        actions.push("Removed book " + to_string(id)); save(); cout << "Book removed.\n";
    }

    void removeStudent() {
        int id = readInt("Student ID to remove: "); Student* s = studentIndex.search(id);
        if (!s) { cout << "Student not found.\n"; return; }
        if (transactions.studentHasActive(id)) { cout << "Student has an active loan and cannot be removed.\n"; return; }
        if (reservations.removeStudent(id)) cout << "Student reservations removed.\n";
        studentIndex.erase(id); students.remove(id); actions.push("Removed student " + to_string(id)); save(); cout << "Student removed.\n";
    }

    void searchBook() {
        int mode = readInt("1. Hash search by ID\n2. Linear search by ID\n3. BST search by title\nChoice: ");
        if (mode == 1 || mode == 2) {
            int id = readInt("Book ID: "); Book* b = (mode == 1) ? bookIndex.search(id) : books.findLinear(id);
            if (b) BookList::print(*b); else cout << "Book not found.\n";
        } else if (mode == 3) titleIndex.search(readSafeText("Exact book title: "), bookIndex);
        else cout << "Invalid choice.\n";
    }

    void searchStudent() {
        int mode = readInt("1. Hash search by ID\n2. Linear search by ID\nChoice: ");
        int id = readInt("Student ID: ");
        Student* s = (mode == 1) ? studentIndex.search(id) : (mode == 2 ? students.findLinear(id) : nullptr);
        if (s) StudentList::print(*s); else cout << "Student not found or invalid choice.\n";
    }

    void issueBook() {
        int bid = readInt("Book ID: "); int sid = readInt("Student ID: ");
        Book* b = bookIndex.search(bid); Student* s = studentIndex.search(sid);
        if (!b || !s) { cout << "Book or student not found.\n"; return; }
        if (hasActiveTransactionForStudentAndBook(sid, bid) || reservations.contains(bid, sid)) {
            cout << "This student already has an active issue or reservation for this book.\n"; return;
        }
        if (!b->available) {
            string answer = readLine("Book is unavailable. Add reservation? (y/n): ");
            if (answer == "y" || answer == "Y") {
                reservations.enqueue(bid, sid);
                actions.push("Reserved book " + to_string(bid) + " for student " + to_string(sid));
                save();
                cout << "Reservation added to the FIFO queue.\n";
            }
            return;
        }
        string due = readDueDate(); b->available = false; int tid = transactions.add(bid, sid, due);
        actions.push("Issued book " + to_string(bid) + " to student " + to_string(sid)); save();
        cout << "Book issued successfully. Transaction ID: " << tid << '\n';
    }

    void returnBook() {
        int bid = readInt("Book ID to return: "); Book* b = bookIndex.search(bid);
        if (!b || b->available || !transactions.activeForBook(bid)) { cout << "No active issue found for this book.\n"; return; }
        transactions.returnBook(bid); b->available = true; actions.push("Returned book " + to_string(bid));
        Reservation r;
        if (reservations.takeForBook(bid, r)) {
            Student* s = studentIndex.search(r.studentId);
            if (s) {
                cout << "Next reservation belongs to " << s->name << " (Student ID " << s->id << ").\n";
                string due = readDueDate(); b->available = false;
                int tid = transactions.add(bid, r.studentId, due);
                actions.push("Auto-issued returned book " + to_string(bid) + " to reserved student " + to_string(r.studentId));
                cout << "Book automatically issued. New transaction ID: " << tid << '\n';
            } else cout << "Reservation student no longer exists; book is available.\n";
        } else cout << "Book returned successfully.\n";
        save();
    }

    void showTransactions() const { transactions.display(); }
    void showReservations() const { reservations.display(); }
    void showActions() const { actions.display(); }
    void showBooks() const { books.display(); }
    void showStudents() const { students.display(); }
    void showBooksAlphabetically() const { titleIndex.display(bookIndex); }

    void binarySearch() { binarySearchBook(books, readInt("Book ID for binary search: ")); }

    void menu() {
        while (true) {
            cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n"
                 << "1. Add book\n2. Display books\n3. Update book\n4. Delete book\n"
                 << "5. Search book (Hash / Linear / BST)\n6. Display books alphabetically (BST)\n"
                 << "7. Merge sort books by title\n8. Merge sort books by author\n"
                 << "9. Add student\n10. Display students\n11. Update student\n12. Delete student\n"
                 << "13. Search student (Hash / Linear)\n14. Merge sort students by name\n"
                 << "15. Issue book\n16. Return book\n17. View transactions / borrowing history\n"
                 << "18. Merge sort transactions by issue date\n19. View reservation queue\n"
                 << "20. View recent actions stack\n21. Binary search book by ID\n"
                 << "22. Save all data\n0. Save and exit\n"
                 << "================================================\n";
            int choice = readInt("Enter choice: ");
            switch (choice) {
                case 1: addBook(); break;
                case 2: showBooks(); break;
                case 3: updateBook(); break;
                case 4: removeBook(); break;
                case 5: searchBook(); break;
                case 6: showBooksAlphabetically(); break;
                case 7: sortAndShowBooks(books, 0); break;
                case 8: sortAndShowBooks(books, 1); break;
                case 9: addStudent(); break;
                case 10: showStudents(); break;
                case 11: updateStudent(); break;
                case 12: removeStudent(); break;
                case 13: searchStudent(); break;
                case 14: sortAndShowStudents(students); break;
                case 15: issueBook(); break;
                case 16: returnBook(); break;
                case 17: showTransactions(); break;
                case 18: sortAndShowTransactions(transactions); break;
                case 19: showReservations(); break;
                case 20: showActions(); break;
                case 21: binarySearch(); break;
                case 22: cout << (save() ? "All data saved successfully.\n" : "Error: could not save all data.\n"); break;
                case 0:
                    if (save()) cout << "Data saved. Goodbye!\n";
                    else cout << "Warning: data could not be saved completely.\n";
                    return;
                default: cout << "Invalid menu choice.\n";
            }
        }
    }
};
int main() {
    Library library;
    library.menu();
    return 0;
}