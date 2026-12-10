# Queue Test Cases

| ID | Type | Test Input | Expected Result | Actual Result | Outcome |
| :--- | :--- | :--- | :--- | :--- | :---: |
| TC1 | Normal | Run the program | Show menu options 1 to 7 and 0 to exit | Menu displayed with all options | Pass |
| TC2 | Edge | Choices 2, 3, 4, 5 and 6 on empty queue | Show empty queue messages and size 0 | Printed Queue is Empty (Underflow), Queue is Empty, and Queue Size: 0 \| Empty: Yes \| Full: No | Pass |
| TC3 | Normal | Choice 1 with loans 101, 102 and 103 | Add 3 loans to the queue | Loans 101, 102 and 103 added | Pass |
| TC4 | Exception | Choice 1 with duplicate 102, then -5 | Reject duplicate and negative loan numbers | Printed duplicate loan error and Invalid loan number | Pass |
| TC5 | Normal | Choice 2, then choice 5 | Remove first loan (FIFO) and display remaining loans | Removed loan 101 and displayed 102 103 | Pass |
| TC6 | Normal | Choices 5 and 6 after removing loan 101 | Display remaining loans and queue size | Displayed 102 103 and Queue Size: 2 \| Empty: No \| Full: No | Pass |
| TC7 | Normal | Choices 3 and 4 | Show front and rear loans | Front Loan: #102 and Rear Loan: #103 | Pass |
| TC8 | Edge | Choice 2 twice, then choice 6 | Remove remaining loans and make queue empty | Removed 102 and 103, then Queue Size: 0 \| Empty: Yes \| Full: No | Pass |
