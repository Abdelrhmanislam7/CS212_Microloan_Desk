# CS212 Microloan Desk

CS212 Data Structures - Project 63 (Microloan Application Desk)
Misr University for Science and Technology

This is a C++ console program. It manages borrowers and their loan applications.

## What the program does

- Add, update, delete and search borrowers
- Submit a loan application for a borrower
- The application waits in a queue until we review it
- Review the next application and approve or reject it
- Undo the last decision
- Show the borrowers sorted by income

## Data structures we used

- Linked List: to store the borrowers
- Queue: for the applications that wait for review (first in, first out)
- Stack: to keep the last decisions, so we can undo (last in, first out)
- BST: to store the loans and search for a loan by its number
- Insertion Sort: to sort the borrowers by income

We wrote all of them by ourselves. We did not use the STL (no std::stack or std::queue).

## How to run

All the code is in the Source_Code folder. The main file is main.cpp.
Keep all the .h files in the same folder as main.cpp.

With Visual Studio:
1. Make a new Empty Project.
2. Add main.cpp and all the .h files.
3. Press Ctrl+F5.

With g++:

    cd Source_Code
    g++ main.cpp -o microloan
    microloan.exe

(On Linux or Mac use ./microloan)

## Try it

1. Choose 1 to add a borrower.
2. Choose 6 to submit a loan for this borrower.
3. Choose 7 to review it and approve it.
4. Choose 12 to see the recent decisions.
5. Choose 13 to undo the last decision.
6. Choose 0 to exit.

## Limitations

- The queue and the stack can hold only 100 items.
- The BST is not balanced. If we add loan numbers in order (1, 2, 3...), the search gets slower.

## Team(7170)

- Abdelrhman islam mohamed - 200069180
- saif allah mohab - 200071958
- Menna sherif moheb - 200078916
- ahmed abdelhamid mosa - 200083231
- Youssef shabban Badawi - 200084646
