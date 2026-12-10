#include <iostream>
#include <iomanip>
#include <string>
#include "Models.h"
#include "LinkedList.h"
#include "stack.h"
#include "queue.h"
#include "BST.h"
#include "sorting.h"
using namespace std;

const int MAX_ACTIVE_LOANS = 3;    

int readInt(string message, int low, int high) {
    int value;
    while (true) {
        cout << message;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
        }
        else if (value < low || value > high) {
            cin.ignore(1000, '\n');
            cout << "Please enter a number from " << low << " to " << high << "." << endl;
        }
        else {
            cin.ignore(1000, '\n');   // remove the Enter left after the number
            return value;
        }
    }
}

double readDouble(string message, double low, double high) {
    double value;
    while (true) {
        cout << message;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
        }
        else if (value < low || value > high) {
            cin.ignore(1000, '\n');
            cout << "Please enter an amount from " << low << " to " << high << "." << endl;
        }
        else {
            cin.ignore(1000, '\n');
            return value;
        }
    }
}

string readText(string message) {
    string text;
    while (true) {
        cout << message;
        getline(cin, text);
        if (text != "")
            return text;
        cout << "This field can't be empty." << endl;
    }
}

// Reads a phone number: 7 to 15 characters, digits only
string readPhone(string message) {
    string phone;
    while (true) {
        cout << message;
        getline(cin, phone);
        int len = phone.length();
        bool ok = (len >= 7 && len <= 15);
        for (int i = 0; i < len; i++) {
            if (phone[i] < '0' || phone[i] > '9')
                ok = false;
        }
        if (ok)
            return phone;
        cout << "Phone must be 7 to 15 digits, numbers only." << endl;
    }
}

void addBorrower() {
    Borrower b;
    b.borrowerID = readInt("Borrower ID (1 to 999999): ", 1, 999999);
    if (searchBorrower(b.borrowerID) != NULL) {
        cout << "Error: borrower ID " << b.borrowerID << " already exists." << endl;
        return;
    }
    b.name = readText("Name: ");
    b.phone = readPhone("Phone: ");
    b.monthlyIncome = readDouble("Monthly income: ", 0, 10000000);
    b.activeLoansCount = 0;

    insertAtEnd(b);
    cout << "Borrower added." << endl;
}

void editBorrower() {
    int id = readInt("Borrower ID: ", 1, 999999);
    if (searchBorrower(id) == NULL) {
        cout << "Borrower ID " << id << " was not found." << endl;
        return;
    }
    // the ID can't change, because loans point to the borrower by ID
    string name = readText("New name: ");
    string phone = readPhone("New phone: ");
    double income = readDouble("New monthly income: ", 0, 10000000);

    updateBorrower(id, name, phone, income);
    cout << "Borrower updated." << endl;
}

void removeBorrower() {
    int id = readInt("Borrower ID: ", 1, 999999);
    if (searchBorrower(id) == NULL) {
        cout << "Borrower ID " << id << " was not found." << endl;
        return;
    }
    // If the borrower still has loans, deleting them would leave
    // loans in the BST that belong to nobody
    int loans = countBorrowerLoans(loanRoot, id);
    if (loans > 0) {
        cout << "Can't delete: borrower " << id << " still has " << loans << " loan(s)." << endl;
        return;
    }
    deleteBorrower(id);
    cout << "Borrower deleted." << endl;
}

void findBorrower() {
    int id = readInt("Borrower ID: ", 1, 999999);
    BorrowerNode* node = searchBorrower(id);
    if (node == NULL) {
        cout << "Borrower ID " << id << " was not found." << endl;
        return;
    }
    printBorrower(node->data);
    cout << "Loans:" << endl;
    if (countBorrowerLoans(loanRoot, id) == 0)
        cout << "No loans." << endl;
    else
        printBorrowerLoans(loanRoot, id);
}

// ===== Loans (Queue + BST) =====

void submitApplication() {
    if (queueIsFull()) {
        cout << "The review queue is full. Review some applications first." << endl;
        return;
    }

    LoanApplication app;
    app.borrowerID = readInt("Borrower ID: ", 1, 999999);
    if (searchBorrower(app.borrowerID) == NULL) {
        cout << "Borrower ID " << app.borrowerID << " was not found." << endl;
        return;
    }
    app.loanNo = readInt("Loan number (1 to 999999): ", 1, 999999);
    if (searchNode(loanRoot, app.loanNo) != NULL) {
        cout << "Error: loan #" << app.loanNo << " already exists." << endl;
        return;
    }
    app.amount = readDouble("Amount (500 to 500000): ", 500, 500000);
    app.durationMonths = readInt("Duration in months (1 to 60): ", 1, 60);
    app.purpose = readText("Purpose: ");
    app.status = "Pending";

    loanRoot = insertNode(loanRoot, app);   // the details go into the BST
    enqueueLoan(app.loanNo);                // the loan number joins the review queue
}

void reviewNext() {
    if (queueIsEmpty()) {
        cout << "No applications waiting for review." << endl;
        return;
    }
if (stackIsFull()) {
    cout << "Decision history is full. Cannot review now." << endl;
    return;
}

    int loanNo;
    dequeueLoan(loanNo);

    // 2. BST: find the loan details
    Node* loan = searchNode(loanRoot, loanNo);
    if (loan == NULL) {
        cout << "Loan #" << loanNo << " was not found." << endl;
        return;
    }

    BorrowerNode* b = searchBorrower(loan->data.borrowerID);
    if (b == NULL) {
        cout << "Borrower was not found." << endl;
        return;
    }

    printLoan(loan->data);
    printBorrower(b->data);

    double installment = loan->data.amount / loan->data.durationMonths;
    cout << "Monthly installment: " << installment << endl;
    if (installment > b->data.monthlyIncome / 2)
        cout << "Warning: the installment is more than half the borrower's income." << endl;

    string decision;
    if (b->data.activeLoansCount >= MAX_ACTIVE_LOANS) {
        cout << "Borrower already has " << MAX_ACTIVE_LOANS << " active loans. Rejected automatically." << endl;
        decision = "Rejected";
    }
    else {
        int choice = readInt("1. Approve  2. Reject: ", 1, 2);
        if (choice == 1)
            decision = "Approved";
        else
            decision = "Rejected";
    }

    loan->data.status = decision;                          // BST
    if (decision == "Approved")
        changeActiveLoans(b->data.borrowerID, 1);          // linked list
    pushDecision(loanNo, b->data.borrowerID, decision);    // stack
}

void findLoan() {
    int loanNo = readInt("Loan number: ", 1, 999999);
    Node* loan = searchNode(loanRoot, loanNo);
    if (loan == NULL)
        cout << "Loan #" << loanNo << " was not found." << endl;
    else
        printLoan(loan->data);
}

void removeLoan() {
    int loanNo = readInt("Loan number: ", 1, 999999);
    Node* loan = searchNode(loanRoot, loanNo);
    if (loan == NULL) {
        cout << "Loan #" << loanNo << " was not found." << endl;
        return;
    }
    if (loan->data.status == "Pending") {
        cout << "Can't delete: loan #" << loanNo << " is still waiting for review." << endl;
        return;
    }
    if (loan->data.status == "Approved")
        changeActiveLoans(loan->data.borrowerID, -1);

    loanRoot = delNode(loanRoot, loanNo);
    cout << "Loan #" << loanNo << " deleted." << endl;
}

void displayLoans() {
    if (loanRoot == NULL) {
        cout << "No loans recorded." << endl;
        return;
    }
    int choice = readInt("1. Inorder  2. Preorder  3. Postorder: ", 1, 3);
    if (choice == 1)
        inorderTraversal(loanRoot);
    else if (choice == 2)
        preorderTraversal(loanRoot);
    else
        postorderTraversal(loanRoot);
}

void undoLastDecision() {
    Decision d;
    if (!peekDecision(d))   // stack is empty
        return;

    Node* loan = searchNode(loanRoot, d.loanNo);
    if (loan == NULL) {
 
        popDecision(d);
        cout << "Loan #" << d.loanNo << " no longer exists, removed from history." << endl;
        return;
    }
    if (queueIsFull()) {
        cout << "The review queue is full, can't undo right now." << endl;
        return;
    }

    if (d.status == "Approved")
        changeActiveLoans(d.borrowerID, -1);   
    loan->data.status = "Pending";
    enqueueLoan(d.loanNo);                     
    popDecision(d);
    cout << "Undone: loan #" << d.loanNo << " is pending again." << endl;
}


void showSummary() {
    cout << "Borrowers: " << getBorrowerCount() << endl;
    cout << "Loans: " << countNodes(loanRoot) << endl;
    cout << "Applications waiting for review: " << queueSize() << endl;
    cout << "Recent decisions: " << stackSize() << endl;
}

void printMenu() {
    cout << "===== Microloan Application Desk =====" << endl;
    cout << "1.  Add borrower" << endl;
    cout << "2.  Update borrower" << endl;
    cout << "3.  Delete borrower" << endl;
    cout << "4.  Search borrower" << endl;
    cout << "5.  Display all borrowers" << endl;
    cout << "6.  Submit loan application" << endl;
    cout << "7.  Review next application" << endl;
    cout << "8.  Show review queue" << endl;
    cout << "9.  Search loan" << endl;
    cout << "10. Delete loan" << endl;
    cout << "11. Display all loans" << endl;
    cout << "12. Show recent decisions" << endl;
    cout << "13. Undo last decision" << endl;
    cout << "14. Borrowers sorted by income" << endl;
    cout << "15. Summary" << endl;
    cout << "0.  Exit" << endl;
}

int main() {
    cout << fixed << setprecision(2);   

    while (true) {
        printMenu();
        int choice = readInt("Choose: ", 0, 15);
        cout << endl;

        switch (choice) {
        case 1:  addBorrower(); break;
        case 2:  editBorrower(); break;
        case 3:  removeBorrower(); break;
        case 4:  findBorrower(); break;
        case 5:  displayBorrowers(); break;
        case 6:  submitApplication(); break;
        case 7:  reviewNext(); break;
        case 8:
            displayQueue();
            cout << "Applications waiting: " << queueSize() << endl;
            break;
        case 9:  findLoan(); break;
        case 10: removeLoan(); break;
        case 11: displayLoans(); break;
        case 12: displayDecisions(); break;
        case 13: undoLastDecision(); break;
        case 14: showIncomeReport(); break;
        case 15: showSummary(); break;
        case 0:
            clearBorrowerList();   
            clearTree(loanRoot);   
            cout << "Goodbye." << endl;
            return 0;
        }
        cout << endl;
    }
}
