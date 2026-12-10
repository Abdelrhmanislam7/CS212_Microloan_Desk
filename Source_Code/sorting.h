#pragma once
#include <iostream>
#include "Models.h"
#include "LinkedList.h" 
using namespace std;

void sortByIncome(Borrower arr[], int size)
{
    for (int i = 1; i < size; i++)
    {
        Borrower key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j].monthlyIncome < key.monthlyIncome)
        {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}


void showIncomeReport()
{
    if (borrowerCount == 0)
    {
        cout << "No borrowers to sort (list is empty)." << endl;
        return;
    }

  
    Borrower* arr = new Borrower[borrowerCount];


    int i = 0;
    BorrowerNode* temp = head;
    while (temp != NULL && i < borrowerCount)
    {
        arr[i] = temp->data;
        i++;
        temp = temp->next;
    }

    sortByIncome(arr, i);

    cout << "Borrowers by monthly income (highest first):" << endl;
    for (int k = 0; k < i; k++)
    {
        cout << k + 1 << ". ";
        printBorrower(arr[k]);
    }

    delete[] arr; 
}
