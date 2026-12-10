# CS212_Microloan_Desk

CS212 Project 63 - Microloan Application Desk
Course: CS212 - Data Structures, Misr University for Science and Technology
Language: C++ (console menu program)

## What the program does

It manages borrowers and loan applications. A borrower sends a loan
application, the application waits in a queue, and then it is reviewed
(approved or rejected). The last decisions can be undone.

## Data structures used

| Structure | Used for |
|---|---|
| Linked List | Borrower records (add, update, delete, search, display) |
| Queue (circular array) | Loan applications waiting for review (FIFO) |
| Stack (array) | Recent decisions, used for Undo (LIFO) |
| BST | Loan records, searched by loan number |
| Insertion Sort | Show borrowers sorted by monthly income |

All structures are written manually. No STL containers are used.

## Folder structure

- Source_Code: all .cpp and .h files
- Report: project report
- Screenshots: screenshots of the program running
- Tests: test cases

## How to compile and run

Main file: Source_Code/main.cpp
The other .h files are included by main.cpp, so keep them in the same folder.

Visual Studio:
1. Create an Empty C++ project.
2. Add main.cpp and all .h files from Source_Code.
3. Press Ctrl+F5.

g++ (terminal):

    cd Source_Code
    g++ main.cpp -o microloan
    ./microloan

On Windows, run microloan.exe instead of ./microloan.

## Quick test scenario

1. Choose 1 and add a borrower.
2. Choose 6 and submit a loan for that borrower.
3. Choose 7 and approve the loan.
4. Choose 12 to see the recent decisions.
5. Choose 13 to undo the last decision.
6. Choose 0 to exit.

## Known limitation

The queue and the stack have a fixed size of 100. The BST is not
balanced, so if loan numbers are added in sorted order, search can
become slow.

## Team

| Name | University ID |
|---|---|
| Abdelrhman islam mohamed | 200069180 |
| saif allah mohab | 200071958 |
| Menna sherif moheb | 200078916 |
| ahmed abdelhamid mosa | 200083231 |
| Youssef shabban Badawi | 200084646 |
