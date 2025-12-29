#include <iostream>
#include <vector>
#include "LinkedList.h"

using std::cout, std::cin, std::endl, std::vector;

// Part 1
LinkedList::LinkedList() : head(nullptr), tail(head) {} // Part 1

void LinkedList::print() { // Part 1
    if (this->head == nullptr) {
        cout << "Empty List" << endl;
        return;
    }

    Node* current = this->head;
    while (current) {
        cout << current->num << " ";
        current = current->next;
    }
    cout << endl;
}

bool LinkedList::hasValue(int val) { // optional practice / challenge (Part 1)
    Node* current = this->head;
    while (current != nullptr) {
        if (current->num == val) {
            return true;
        }
        current = current->next;
    }
    return false; // update to provide correct boolean value
}

void LinkedList::printReverse(){ // optional practice / challenge (Part 1)
    if (this->head == nullptr) {
        cout << "Empty List" << endl;
    }
    printr(head);
    cout << endl;
}

void LinkedList::printr(Node* node) {
    if (node == nullptr) {
        return;
    }
    printr(node->next);
    cout << node->num << " ";
}

// Part 2
void LinkedList::insertHead(int val) { // Part 2
    Node* new_val = new Node(val);
    new_val->next = this->head;
    this->head = new_val;

    if (this->tail == nullptr) {
        this->tail = new_val;
    }
}

void LinkedList::insertAfter(int val, int valToInsertAfter) { // Part 2
    if (this->head == nullptr) {
        insertHead(val);
        return;
    }

    Node* current = this->head;
    while (current != nullptr) {
        if (current->num == valToInsertAfter) {
            Node* newNode = new Node(val);
            newNode->next = current->next;
            current->next = newNode;

            if (current == this->tail) {
                this->tail = newNode;
            }
            return;
        }
        current = current->next;
    }
    insertTail(val);
}

 void LinkedList::insertTail(int val) { // optional practice / challenge (Part 2)
    Node* newNode = new Node(val);
    if (this->tail == nullptr) {
        this->head = newNode;
        this->tail = newNode;
    }
    else {
        this->tail->next = newNode;
        this->tail = newNode;
    }
}  

LinkedList::LinkedList(int val) : head(nullptr), tail(head) { // optional practice / challenge (Part 2)
    this->head = new Node(val);
    this->tail = this->head;
}

LinkedList::LinkedList(std::vector<int> nums) : head(nullptr), tail(head) { // optional practice / challenge (Part 2)
    this->head = nullptr;
    this->tail = nullptr;
    for (int val : nums) {
        insertTail(val);
    }
}

// Part 3
void LinkedList::insertBefore(int val, int valToInsertBefore) { // Part 3
    if (this->head == nullptr) {
        insertHead(val);
        return;
    }

    if (this->head->num == valToInsertBefore) {
        insertHead(val);
        return;
    }

    Node* current = this->head->next;
    Node* previous = this->head;

    while (current != nullptr) {
        if (current->num == valToInsertBefore) {
            Node* newNode = new Node(val);
            newNode->next = current;
            previous->next = newNode;
            return;
        }
        previous = current;
        current = current->next;
    }
}

void LinkedList::remove(int val) { // Part 3
    if (this->head == nullptr) {
        return;
    }

    else if (this->head->num == val) {
        Node* nodeToDelete = this->head;
        this->head = this->head->next;
        if (this->head == nullptr) {
            this->tail = nullptr;
        }
        delete nodeToDelete;
        return;
    }

    Node* current = this->head->next;
    Node* previous = this->head;

    while (current != nullptr) {
        if (current->num == val) {
            previous->next = current->next;
            if (current == this->tail) {
                this->tail = previous;
            }
            delete current;
            return;
        }
        previous = current;
        current = current->next;
    }
}

void LinkedList::removeAfter(int valToFindAndRemoveValAfter) { // optional practice / challenge (Part 3)
    if (this->head == nullptr) {
        return; 
    }

    Node* current = this->head;
    while (current != nullptr) {
        if (current->num == valToFindAndRemoveValAfter) {
            if (current->next != nullptr) { 
                Node* nodeToDelete = current->next;
                current->next = nodeToDelete->next; 

                if (nodeToDelete == this->tail) {
                    this->tail = current;
                }
                delete nodeToDelete; 
            }
            return; 
        }
        current = current->next;
    }
}

void LinkedList::removeBefore(int valToFindAndRemoveValBefore) { // optional practice / challenge (Part 3)
    if (this->head == nullptr || this->head->next == nullptr) {
        return;
    }

    if (this->head->next->num == valToFindAndRemoveValBefore) {
        Node* nodeToDelete = this->head;
        this->head = this->head->next;
        delete nodeToDelete;
        return;
    }

    Node* current = this->head->next->next; // Starts 2 nodes after head
    Node* previous = this->head->next;       // Node directly before current
    Node* twoBefore = this->head;           // Node two steps before current (node to potentially remove)

    while (current != nullptr) {
        if (current->num == valToFindAndRemoveValBefore) {
            twoBefore->next = current; 
            if (twoBefore == this->head) { 
                this->head = current; 
            }
            delete previous; 
            return;
        }
        twoBefore = previous;
        previous = current;
        current = current->next;
    }
}

// void LinkedList::removeAll(int val) { // optional practice / challenge (Part 3)
//     if (this->head == nullptr) {
//         return;
//     }

//     while (this-> head != nullptr && this->head->num == val) {

//     }
// }

// Part 4
void LinkedList::clear() { // Part 4
    while (head) {
        Node* nextNode = head->next;
        delete head;
        head = nextNode;
    }
    this->tail = nullptr;
}

LinkedList::~LinkedList() { // Part 4
    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

LinkedList::LinkedList(const LinkedList& src) : head(nullptr), tail(nullptr) { // Part 4
    Node* currentSrc = src.head;
    while (currentSrc != nullptr) {
        insertTail(currentSrc->num);
        currentSrc = currentSrc->next;
    }
}

LinkedList& LinkedList::operator=(const LinkedList& src) { // Part 4
    if (this == &src) {
        return *this;
    }

    clear();

    Node* currentSrc = src.head;
    while (currentSrc != nullptr) {
        insertTail(currentSrc->num);
        currentSrc = currentSrc->next;
    }

    return *this;
}

// Provided
void LinkedList::makeTestList() {
    // a really bad way to create a list, 
    //    but it will let you practice traversing before building your own list.
    Node* x = new Node(5);
    head = x;
    x = new Node(14);
    head->next = x;
    x = new Node(8);
    head->next->next = x;
    x = new Node(33);
    head->next->next->next = x;
    tail = x;
} 
