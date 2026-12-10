#pragma once
#include <iostream>
#include <string>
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

void printLoan(LoanApplication a) {
    cout << "Loan #" << a.loanNo
        << " | Borrower ID: " << a.borrowerID
        << " | Amount: " << a.amount
        << " | Months: " << a.durationMonths
        << " | Status: " << a.status
        << " | Purpose: " << a.purpose << endl;
}

Node* searchNode(Node* root, int key) {

    if (root == NULL) return NULL;

    if (root->data.loanNo == key) return root;

    if (key > root->data.loanNo)
        return searchNode(root->right, key);

    else
        return searchNode(root->left, key);
}

Node* insertNode(Node* root, LoanApplication app) {

    if (root == NULL)
        return new Node(app);

    if (app.loanNo < root->data.loanNo)
        root->left = insertNode(root->left, app);
    else
        root->right = insertNode(root->right, app);


    return root;
}

Node* getSuccessor(Node* curr) {
    curr = curr->right;
    while (curr != NULL && curr->left != NULL)
        curr = curr->left;
    return curr;
}

Node* delNode(Node* root, int x) {
    if (root == NULL)
        return root;

    if (root->data.loanNo > x)
        root->left = delNode(root->left, x);
    else if (root->data.loanNo < x)
        root->right = delNode(root->right, x);
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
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

void inorderTraversal(Node* node) {
    if (node == NULL)
        return;

    inorderTraversal(node->left);

    printLoan(node->data);

    inorderTraversal(node->right);
}

void preorderTraversal(Node* node) {
    if (node == NULL)
        return;

    printLoan(node->data);

    preorderTraversal(node->left);

    preorderTraversal(node->right);
}

void postorderTraversal(Node* node) {
    if (node == NULL)
        return;

    postorderTraversal(node->left);

    postorderTraversal(node->right);

    printLoan(node->data);
}

int countNodes(Node* node) {
    if (node == NULL)
        return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

int countBorrowerLoans(Node* node, int borrowerID) {
    if (node == NULL)
        return 0;
    int count = 0;
    if (node->data.borrowerID == borrowerID)
        count = 1;
    return count + countBorrowerLoans(node->left, borrowerID)
        + countBorrowerLoans(node->right, borrowerID);
}

void printBorrowerLoans(Node* node, int borrowerID) {
    if (node == NULL)
        return;
    printBorrowerLoans(node->left, borrowerID);
    if (node->data.borrowerID == borrowerID)
        printLoan(node->data);
    printBorrowerLoans(node->right, borrowerID);
}

void clearTree(Node* node) {
    if (node == NULL)
        return;
    clearTree(node->left);
    clearTree(node->right);
    delete node;
}
