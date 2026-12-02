#pragma once
#include <iostream>
#include "Models.h"
using namespace std;


struct BorrowerNode {
    Borrower data;
    BorrowerNode* next;
};

BorrowerNode* head = NULL;   
int borrowerCount = 0;     

bool isListEmpty() {
    return head == NULL;
}


int getBorrowerCount() {
    return borrowerCount;
}


BorrowerNode* searchBorrower(int id) {
    BorrowerNode* temp = head;
    while (temp != NULL) {
        if (temp->data.borrowerID == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

bool insertAtBegin(Borrower b) {
    if (searchBorrower(b.borrowerID) != NULL) {
        cout << "Error: borrower ID " << b.borrowerID << " already exists." << endl;
        return false;
    }
    BorrowerNode* newNode = new BorrowerNode;
    newNode->data = b;
    newNode->next = head;   
    head = newNode;        
    borrowerCount++;
    return true;
}


bool insertAtEnd(Borrower b) {
    if (searchBorrower(b.borrowerID) != NULL) {
        cout << "Error: borrower ID " << b.borrowerID << " already exists." << endl;
        return false;
    }
    BorrowerNode* newNode = new BorrowerNode;
    newNode->data = b;
    newNode->next = NULL;

    if (head == NULL) {          
        head = newNode;
    } else {
        BorrowerNode* temp = head;
        while (temp->next != NULL)   
            temp = temp->next;
        temp->next = newNode;
    }
    borrowerCount++;
    return true;
}

bool deleteBorrower(int id) {
    if (head == NULL) {
        cout << "The list is empty, nothing to delete." << endl;
        return false;
    }

    
    if (head->data.borrowerID == id) {
        BorrowerNode* toDelete = head;
        head = head->next;
        delete toDelete;
        borrowerCount--;
        return true;
    }

    BorrowerNode* prev = head;
    BorrowerNode* curr = head->next;
    while (curr != NULL && curr->data.borrowerID != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        cout << "Borrower ID " << id << " was not found." << endl;
        return false;
    }

    prev->next = curr->next;   
    delete curr;
    borrowerCount--;
    return true;
}

bool updateBorrower(int id, string newName, string newPhone, double newIncome) {
    BorrowerNode* node = searchBorrower(id);
    if (node == NULL) {
        cout << "Borrower ID " << id << " was not found." << endl;
        return false;
    }
    node->data.name = newName;
    node->data.phone = newPhone;
    node->data.monthlyIncome = newIncome;
    return true;
}


bool changeActiveLoans(int id, int change) {
    BorrowerNode* node = searchBorrower(id);
    if (node == NULL)
        return false;
    if (node->data.activeLoansCount + change < 0)
        return false;      
    node->data.activeLoansCount += change;
    return true;
}


void printBorrower(const Borrower& b) {
    cout << "ID: " << b.borrowerID
         << " | Name: " << b.name
         << " | Phone: " << b.phone
         << " | Income: " << b.monthlyIncome
         << " | Active loans: " << b.activeLoansCount << endl;
}


void displayBorrowers() {
    if (head == NULL) {
        cout << "No borrowers to display (list is empty)." << endl;
        return;
    }
    cout << "Borrowers (" << borrowerCount << "):" << endl;
    BorrowerNode* temp = head;
    while (temp != NULL) {
        printBorrower(temp->data);
        temp = temp->next;
    }
}

void clearBorrowerList() {
    while (head != NULL) {
        BorrowerNode* temp = head;
        head = head->next;
        delete temp;
    }
    borrowerCount = 0;
}
