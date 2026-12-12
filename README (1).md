# CS212 Microloan Application Desk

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

We wrote all of them without the STL (no std::stack, std::queue, std::list or std::map).
We also used an AI assistant to review the code, help write parts of it and run tests TC-13 to TC-22.
This is explained in the References and Acknowledgements section of the report.

## How to run

All the code is in the Source_Code folder. The main file is main.cpp.
Keep all the .h files in the same folder as main.cpp.
Only compile main.cpp. It includes all the .h files by itself.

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

## Tests

All 22 test cases are in Tests/Main_Integration_Test_Cases.md.
Each test has its screenshots in the Screenshots folder with the same number (TC-13 uses MAIN_13).

For TC-21 and TC-22 (full queue and full stack), change MAX_QUEUE in queue.h and
MAX_DECISIONS in stack.h from 100 to 3, run the tests, then change them back to 100.

## Limitations

- The queue and the stack can hold only 100 items.
- The BST is not balanced. If we add loan numbers in order (1, 2, 3...), the search gets slower.

## Team (Section 7170)

| # | Full Name | University ID |
|---|---|---|
| 1 | Abdelrhman Islam Mohamed | 200069180 |
| 2 | Saif Allah Mohab | 200071958 |
| 3 | Ahmed Abdulhamid Mousa | 200083231 |
| 4 | Menna Sherif Moheb | 200078916 |
| 5 | Youssef Shabban Badawi | 200084646 |
