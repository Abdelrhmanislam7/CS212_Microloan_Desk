#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
#include "Models.h"
using namespace std;

struct Node {
    LoanApplication data;
    struct Node* left, * right;
    Node(LoanApplication data) {
        this->data = data;
        left = right = NULL;
    }
};

Node* loanRoot = NULL;  
int loanCount = 0;       


void printLoanHeader() {
    cout << left
        << setw(8) << "Loan#"
        << setw(10) << "Borrower"
        << setw(12) << "Amount"
        << setw(8) << "Months"
        << setw(10) << "Status"
        << "Purpose" << right << endl;
}

void printLoan(const LoanApplication& a) {
    cout << left
        << setw(8) << a.loanNo
        << setw(10) << a.borrowerID
        << setw(12) << fixed << setprecision(2) << a.amount
        << setw(8) << a.durationMonths
        << setw(10) << a.status
        << a.purpose << right << endl;
}

Node* searchNode(Node* root, int key) {

    if (root == nullptr) return nullptr;

    if (root->data.loanNo == key) return root;

    if (key > root->data.loanNo)
        return searchNode(root->right, key);

    else
        return searchNode(root->left, key);
}

Node* insertNode(Node* root, LoanApplication app) {

    if (root == nullptr)
        return new Node(app);

    if (app.loanNo < root->data.loanNo)
        root->left = insertNode(root->left, app);
    else
        root->right = insertNode(root->right, app);

    return root;
}

Node* getSuccessor(Node* curr) {
    curr = curr->right;
    while (curr != nullptr && curr->left != nullptr)
        curr = curr->left;
    return curr;
}

Node* delNode(Node* root, int x) {
    if (root == nullptr)
        return root;

    if (root->data.loanNo > x)
        root->left = delNode(root->left, x);
    else if (root->data.loanNo < x)
        root->right = delNode(root->right, x);
    else {
  
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* succ = getSuccessor(root);
        root->data = succ->data;
        root->right = delNode(root->right, succ->data.loanNo);
    }
    return root;
}

void inorderTraversal(struct Node* node) {
    if (node == NULL)
        return;

    inorderTraversal(node->left);

    printLoan(node->data);

    inorderTraversal(node->right);
}

void preorderTraversal(struct Node* node) {
    if (node == NULL)
        return;

    printLoan(node->data);

    preorderTraversal(node->left);

    preorderTraversal(node->right);
}

void postorderTraversal(struct Node* node) {
    if (node == NULL)
        return;

    postorderTraversal(node->left);

    postorderTraversal(node->right);

    printLoan(node->data);
}

int getHeight(Node* root, int h) {
    if (root == nullptr) return h - 1;
    return max(getHeight(root->left, h + 1),
        getHeight(root->right, h + 1));
}


bool bstIsEmpty() {
    return loanRoot == NULL;
}

int bstSize() {
    return loanCount;
}

Node* searchLoan(int loanNo) {
    return searchNode(loanRoot, loanNo);
}

bool insertLoan(const LoanApplication& app) {
    if (app.loanNo <= 0) {
        cout << "Invalid loan number." << endl;
        return false;
    }
    if (searchNode(loanRoot, app.loanNo) != nullptr) {
        cout << "Error: loan #" << app.loanNo << " already exists. Loan numbers must be unique." << endl;
        return false;
    }
    loanRoot = insertNode(loanRoot, app);
    loanCount++;
    return true;
}

bool deleteLoan(int loanNo) {
    if (bstIsEmpty()) {
        cout << "There are no loans to delete." << endl;
        return false;
    }
    if (searchNode(loanRoot, loanNo) == nullptr) {
        cout << "Loan #" << loanNo << " was not found." << endl;
        return false;
    }
    loanRoot = delNode(loanRoot, loanNo);
    loanCount--;
    return true;
}

void displayLoansInorder() {
    if (bstIsEmpty()) { cout << "No loans recorded." << endl; return; }
    cout << "Loans, inorder (sorted by loan number), " << loanCount << " total:" << endl;
    printLoanHeader();
    inorderTraversal(loanRoot);
}

void displayLoansPreorder() {
    if (bstIsEmpty()) { cout << "No loans recorded." << endl; return; }
    cout << "Loans, preorder (root first), " << loanCount << " total:" << endl;
    printLoanHeader();
    preorderTraversal(loanRoot);
}

void displayLoansPostorder() {
    if (bstIsEmpty()) { cout << "No loans recorded." << endl; return; }
    cout << "Loans, postorder (children first), " << loanCount << " total:" << endl;
    printLoanHeader();
    postorderTraversal(loanRoot);
}
void printTree(struct Node* node, int depth) {
    if (node == NULL)
        return;
    printTree(node->right, depth + 1);
    for (int i = 0; i < depth; i++)
        cout << "        ";
    cout << node->data.loanNo << endl;
    printTree(node->left, depth + 1);
}

void displayTreeShape() {
    if (bstIsEmpty()) { cout << "No loans recorded." << endl; return; }
    cout << "Tree shape (tilt your head left: root on the left, bigger numbers above):" << endl;
    printTree(loanRoot, 0);
}

int bstHeight() {
    return getHeight(loanRoot, 0) + 1;
}

int countLoansRec(struct Node* node, int borrowerID, const string& status) {
    if (node == NULL)
        return 0;
    int match = 0;
    bool idOk = (borrowerID == -1 || node->data.borrowerID == borrowerID);
    bool statusOk = (status == "" || node->data.status == status);
    if (idOk && statusOk)
        match = 1;
    return match
        + countLoansRec(node->left, borrowerID, status)
        + countLoansRec(node->right, borrowerID, status);
}

int countLoans(int borrowerID, const string& status) {
    return countLoansRec(loanRoot, borrowerID, status);
}

int findLoanRec(struct Node* node, int borrowerID) {
    if (node == NULL)
        return -1;
    if (node->data.borrowerID == borrowerID)
        return node->data.loanNo;
    int found = findLoanRec(node->left, borrowerID);
    if (found != -1)
        return found;
    return findLoanRec(node->right, borrowerID);
}

int findLoanOfBorrower(int borrowerID) {
    return findLoanRec(loanRoot, borrowerID);
}

void listBorrowerLoansRec(struct Node* node, int borrowerID) {
    if (node == NULL)
        return;
    listBorrowerLoansRec(node->left, borrowerID);
    if (node->data.borrowerID == borrowerID)
        printLoan(node->data);
    listBorrowerLoansRec(node->right, borrowerID);
}

void listBorrowerLoans(int borrowerID) {
    if (countLoans(borrowerID, "") == 0) {
        cout << "No loan records for this borrower." << endl;
        return;
    }
    printLoanHeader();
    listBorrowerLoansRec(loanRoot, borrowerID);
}

void clearTree(struct Node* node) {
    if (node == NULL)
        return;
    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

void clearLoans() {
    clearTree(loanRoot);
    loanRoot = NULL;
    loanCount = 0;
}
