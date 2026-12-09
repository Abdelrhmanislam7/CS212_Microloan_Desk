#pragma once
#include <iostream>
#include <string>
#include "Models.h"
using namespace std;

const int MAX_QUEUE = 100;
int queueArr[MAX_QUEUE];
int front = -1, rear = -1;

bool queueIsEmpty() {
    return front == -1;
}

bool queueIsFull() {
    return (rear + 1) % MAX_QUEUE == front;
}

int queueSize() {
    if (queueIsEmpty())
        return 0;
    return (rear - front + MAX_QUEUE) % MAX_QUEUE + 1;
}

bool queueContains(int loanNo) {
    if (queueIsEmpty())
        return false;
    int i = front;
    while (true) {
        if (queueArr[i] == loanNo)
            return true;
        if (i == rear)
            break;
        i = (i + 1) % MAX_QUEUE;
    }
    return false;
}

bool enqueueLoan(int loanNo) {
    if (loanNo <= 0) {
        cout << "Invalid loan number.\n";
        return false;
    }
    if (queueIsFull()) {
        cout << "Queue is Full (Overflow)\n";
        return false;
    }
    if (queueContains(loanNo)) {
        cout << "Error: loan #" << loanNo << " is already in the queue.\n";
        return false;
    }
    if (front == -1) {
        front = rear = 0;
    }
    else {
        rear = (rear + 1) % MAX_QUEUE;
    }
    queueArr[rear] = loanNo;
    cout << "Loan #" << loanNo << " added to the review queue.\n";
    return true;
}
bool dequeueLoan(int& loanNo) {
    if (queueIsEmpty()) {
        cout << "Queue is Empty (Underflow)\n";
        return false;
    }
    loanNo = queueArr[front];
    cout << "Loan #" << loanNo << " taken from the review queue.\n";
    if (front == rear) {
        front = rear = -1;
    }
    else {
        front = (front + 1) % MAX_QUEUE;
    }
    return true;
}

bool peekLoan(int& loanNo) {
    if (queueIsEmpty()) {
        cout << "Queue is Empty\n";
        return false;
    }
    loanNo = queueArr[front];
    return true;
}

bool getRearLoan(int& loanNo) {
    if (queueIsEmpty()) {
        cout << "Queue is Empty\n";
        return false;
    }
    loanNo = queueArr[rear];
    return true;
}

void displayQueue() {
    if (queueIsEmpty()) {
        cout << "Queue is Empty\n";
        return;
    }
    cout << "Loans waiting for review (front to rear): ";
    int i = front;
    while (true) {
        cout << queueArr[i] << " ";
        if (i == rear)
            break;
        i = (i + 1) % MAX_QUEUE;
    }
    cout << endl;
}
