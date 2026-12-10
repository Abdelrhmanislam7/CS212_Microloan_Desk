# Linked List Test Cases

| ID | Type | Test Input | Expected Result | Actual Result | Outcome |
| :--- | :--- | :--- | :--- | :--- | :--- |
| TC1 | Normal | Run the program | Show menu from 1 to 7 | Menu showed 7 options | Pass |
| TC2 | Edge | Choice 6, then choice 3 (ID: 100) on empty list | Show empty list message | Printed list is empty and nothing to delete | Pass |
| TC3 | Normal | Add IDs 101, 102 at end, then choice 2 (ID: 100, omer), then choice 6 | Add ID 100 at beginning and display 3 borrowers | Added at head and displayed 3 borrowers | Pass |
| TC4 | Exception | Choice 1 with existing ID 101 (khaled) | Reject duplicate ID | Printed error that borrower ID 101 already exists | Pass |
| TC5 | Normal / Edge | Choice 4 (ID: 101), then choice 4 (ID: 999) | Show ID 101 details, and not found for 999 | Printed ID 101 info and Borrower not found for 999 | Pass |
| TC6 | Normal | Choice 3 (ID: 101), then choice 6 | Delete ID 101 and keep 100 linked to 102 | Deleted ID 101 and displayed remaining 2 borrowers | Pass |
| TC7 | Edge | Choice 3 (ID: 100) to delete head, then choice 3 (ID: 102) to delete last node | Move head to 102, then make list empty | Head updated to 102, then list became empty | Pass |
| TC8 | Exception | Enter "abc" for choice, then enter 9 | Ask for a number and reject choice 9 | Printed invalid input message, then invalid choice | Pass |
| TC9 | Normal | Choice 5 (ID: 102, Sara Mohamed, 0199, 8000), then choice 6 | Update name, phone, and income for ID 102 | Printed Borrower updated and showed new data | Pass |
