#include <iostream>
#include <string>
#include <cassert>
#include <stdexcept>

using namespace std;

// ##########################################################
// CMP2003 - Data Structures LAB 6
// Array-Based Linked List + Recursion
// ##########################################################

// ##########################################################
// PART 1 - ARRAY-BASED LINKED LIST
// ##########################################################

template <class Type>
struct cellType {
    Type info;
    int next;
};

template <class Type>
class arrayLinkedList {
public:
    arrayLinkedList(int capacity = 100);
    ~arrayLinkedList();

    arrayLinkedList(const arrayLinkedList&) = delete;
    arrayLinkedList& operator=(const arrayLinkedList&) = delete;

    // ---------- Given ----------
    bool isEmptyList() const;
    bool isFullList() const;
    int length() const;

    void print() const;
    void printCells() const;
    void reversePrint() const;

    // ---------- Your Tasks ----------
    int search(const Type& item) const;       // Q1
    void insertFirst(const Type& newItem);    // Q2
    void insertLast(const Type& newItem);     // Q3
    void deleteNode(const Type& item);        // Q4

protected:
    int getNode();
    void freeNode(int index);
    void reversePrintFrom(int index) const;   // R2

    cellType<Type>* cells;
    int capacity;
    int head;
    int freeHead;
    int count;
};

// ==========================================================
// PROVIDED IMPLEMENTATIONS
// ==========================================================

template <class Type>
arrayLinkedList<Type>::arrayLinkedList(int cap) {
    capacity = (cap > 0) ? cap : 100;

    cells = new cellType<Type>[capacity]();

    // Initially, every cell is free:
    // 0 -> 1 -> 2 -> ... -> capacity-1 -> -1
    for (int i = 0; i < capacity - 1; i++) {
        cells[i].next = i + 1;
    }

    cells[capacity - 1].next = -1;

    freeHead = 0;
    head = -1;
    count = 0;
}

template <class Type>
arrayLinkedList<Type>::~arrayLinkedList() {
    delete[] cells;
}

template <class Type>
bool arrayLinkedList<Type>::isEmptyList() const {
    return head == -1;
}

template <class Type>
bool arrayLinkedList<Type>::isFullList() const {
    return freeHead == -1;
}

template <class Type>
int arrayLinkedList<Type>::length() const {
    return count;
}

template <class Type>
void arrayLinkedList<Type>::print() const {
    for (int i = head; i != -1; i = cells[i].next) {
        cout << cells[i].info << " ";
    }
}

template <class Type>
void arrayLinkedList<Type>::printCells() const {
    cout << "   head = " << head
         << ", freeHead = " << freeHead
         << ", count = " << count << endl;

    for (int i = 0; i < capacity; i++) {
        cout << "   [" << i << "]  info = " << cells[i].info
             << "\tnext = " << cells[i].next << endl;
    }
}

template <class Type>
int arrayLinkedList<Type>::getNode() {
    if (freeHead == -1) {
        return -1;
    }

    int index = freeHead;
    freeHead = cells[index].next;
    cells[index].next = -1;

    return index;
}

template <class Type>
void arrayLinkedList<Type>::freeNode(int index) {
    cells[index].next = freeHead;
    freeHead = index;
}

template <class Type>
void arrayLinkedList<Type>::reversePrint() const {
    reversePrintFrom(head);
}

// ==========================================================
// PART 1 - YOUR IMPLEMENTATIONS
// ==========================================================

// Q1 - search
// Return the index of the first matching cell, or -1.

template <class Type>
int arrayLinkedList<Type>::search(const Type& item) const {
    for (int i = head; i != -1; i = cells[i].next) {
        if (cells[i].info == item) {
            return i;
        }
    }

    return -1;
}

// Q2 - insertFirst
// Insert a new item at the front of the list.

template <class Type>
void arrayLinkedList<Type>::insertFirst(const Type& newItem) {
    int i = getNode();

    if (i == -1) {
        cerr << "Cannot insert: the list is full." << endl;
        return;
    }

    cells[i].info = newItem;
    cells[i].next = head;
    head = i;

    count++;
}

// Q3 - insertLast
// Insert a new item at the end of the list.

template <class Type>
void arrayLinkedList<Type>::insertLast(const Type& newItem) {
    int i = getNode();

    if (i == -1) {
        cerr << "Cannot insert: the list is full." << endl;
        return;
    }

    cells[i].info = newItem;
    cells[i].next = -1;

    if (head == -1) {
        head = i;
    } else {
        int current = head;

        while (cells[current].next != -1) {
            current = cells[current].next;
        }

        cells[current].next = i;
    }

    count++;
}

// Q4 - deleteNode
// Remove the first cell whose info matches item.

template <class Type>
void arrayLinkedList<Type>::deleteNode(const Type& item) {
    if (head == -1) {
        cerr << "You cannot delete from an empty list." << endl;
        return;
    }

    
    if (cells[head].info == item) {
        int old = head;
        head = cells[head].next;

        freeNode(old);
        count--;

        return;
    }

    
    int prev = head;
    int current = cells[head].next;

    while (current != -1 && !(cells[current].info == item)) {
        prev = current;
        current = cells[current].next;
    }

    
    if (current == -1) {
        cerr << "The item to be deleted is not on the list."
             << endl;
        return;
    }

    
    cells[prev].next = cells[current].next;

    freeNode(current);
    count--;
}

// ##########################################################
// PART 2 - RECURSION
// ##########################################################

// R1 - isPalindrome
// Check whether s[left..right] is a palindrome.
// No loops: use recursion.

bool isPalindrome(const string& s, int left, int right) {
    if (left >= right) {
        return true;
    }

    if (s[left] != s[right]) {
        return false;
    }

   
    return isPalindrome(s, left + 1, right - 1);
}

// Starting call for isPalindrome
bool isPalindrome(const string& s) {
    return isPalindrome(s, 0, static_cast<int>(s.length()) - 1);
}

// R2 - reversePrintFrom
// Print the list backwards using recursion.
// No loops: print after the recursive call.

template <class Type>
void arrayLinkedList<Type>::reversePrintFrom(int index) const {
    
    if (index == -1) {
        return;
    }

    
    reversePrintFrom(cells[index].next);

    
    cout << cells[index].info << " ";
}

// ==========================================================
// EXAMPLE MAIN
// ==========================================================

#ifndef AUTOGRADING

int main() {
    cout << "=== Part 1: array-based linked list (capacity 5) ==="
         << endl;

    arrayLinkedList<int> list(5);

    cout << "Empty list, every cell is free:" << endl;
    list.printCells();

    try {
        list.insertFirst(20);
        list.insertFirst(10);

        cout << "\nQ2 insertFirst 20, 10 : ";
        list.print();
        cout << endl;
    } catch (const exception& e) {
        cout << "\n" << e.what() << endl;
    }

    try {
        list.insertLast(30);
        list.insertLast(40);

        cout << "Q3 insertLast 30, 40  : ";
        list.print();
        cout << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    try {
        int found = list.search(30);
        int missing = list.search(99);

        cout << "Q1 search(30) = cell " << found
             << ", search(99) = " << missing
             << "  (-1 = not found)" << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    try {
        list.deleteNode(20);

        cout << "Q4 deleteNode(20)     : ";
        list.print();
        cout << endl;

        list.insertFirst(5);

        cout << "insertFirst(5)        : ";
        list.print();
        cout << "  <- reuses the freed cell" << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "The array now:" << endl;
    list.printCells();

    cout << "\n=== Part 2: recursion ===" << endl;

    try {
        for (string w : {
                 "racecar", "abba", "a", "", "abca", "recursion"
             }) {
            bool result = isPalindrome(w);

            cout << "R1 isPalindrome(\"" << w << "\") = "
                 << (result ? "true" : "false") << endl;
        }
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    try {
        cout << "R2 print()        : ";
        list.print();

        cout << "\nR2 reversePrint() : ";
        list.reversePrint();

        cout << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== DONE ===  (push to GitHub to get your score)"
         << endl;

    return 0;
}

#endif
