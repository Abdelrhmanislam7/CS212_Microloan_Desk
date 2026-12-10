#pragma once
#include <iostream>
#include <string>
#include "Models.h"
using namespace std;

const int MAX_DECISIONS = 100;
Decision decisions[MAX_DECISIONS];
int decisionTop = -1;

bool stackIsEmpty() {
    return decisionTop == -1;
}

bool stackIsFull() {
    return decisionTop == MAX_DECISIONS - 1;
}

int stackSize() {
    return decisionTop + 1;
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
        decisionTop++;
        decisions[decisionTop].loanNo = loanNo;
        decisions[decisionTop].borrowerID = borrowerID;
        decisions[decisionTop].status = status;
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
        d = decisions[decisionTop];
        cout << "Removed decision: Loan #" << d.loanNo
            << " | Borrower ID: " << d.borrowerID
            << " | " << d.status << "\n";
        decisionTop--;
        return true;
    }
}

bool peekDecision(Decision& d) {
    if (stackIsEmpty()) {
        cout << "No recent decisions.\n";
        return false;
    }
    else {
        d = decisions[decisionTop];
        return true;
    }
}

void displayDecisions() {
    if (stackIsEmpty()) {
        cout << "No recent decisions.\n";
    }
    else {
        cout << "Recent decisions (latest to oldest):\n";
        for (int i = decisionTop; i >= 0; i--) {
            cout << "Loan #" << decisions[i].loanNo
                << " | Borrower ID: " << decisions[i].borrowerID
                << " | " << decisions[i].status << "\n";
        }
    }
}
