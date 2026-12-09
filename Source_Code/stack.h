#pragma once
#include <iostream>
#include <string>
#include "Models.h"
using namespace std;

Decision decisions[100];
int top = -1;
int n = 100;

bool stackIsEmpty() {
    return top == -1;
}

bool stackIsFull() {
    return top == n - 1;
}

int stackSize() {
    return top + 1;
}

bool pushDecision(int loanNo, int borrowerID, string status) {
    if (status != "Approved" && status != "Rejected") {
        cout << "Invalid status! Use Approved or Rejected.\n";
        return false;
    }
    if (stackIsFull()) {
        cout << "Stack Overflow! Cannot add decision.\n";
        return false;
    }
    else {
        top++;
        decisions[top].loanNo = loanNo;
        decisions[top].borrowerID = borrowerID;
        decisions[top].status = status;
        cout << "Decision for loan #" << loanNo << " (" << status << ") added to recent decisions.\n";
        return true;
    }
}

bool popDecision(Decision& d) {
    if (stackIsEmpty()) {
        cout << "Stack Underflow! No recent decisions.\n";
        return false;
    }
    else {
        d = decisions[top];
        cout << "Removed decision: Loan #" << d.loanNo
            << " | Borrower ID: " << d.borrowerID
            << " | " << d.status << "\n";
        top--;
        return true;
    }
}

bool peekDecision(Decision& d) {
    if (stackIsEmpty()) {
        cout << "No recent decisions.\n";
        return false;
    }
    else {
        d = decisions[top];
        return true;
    }
}

void displayDecisions() {
    if (stackIsEmpty()) {
        cout << "No recent decisions.\n";
    }
    else {
        cout << "Recent decisions (latest to oldest):\n";
        for (int i = top; i >= 0; i--) {
            cout << "Loan #" << decisions[i].loanNo
                << " | Borrower ID: " << decisions[i].borrowerID
                << " | " << decisions[i].status << "\n";
        }
    }
}
