# Linked List Test Cases

| ID | Test Case | Input | Expected Result | Actual Result | Status | Screenshot |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | Open main menu | Run the program | Show menu options from 1 to 7 | Menu showed 7 options and asked for choice | Pass | LL_01_menu.png |
| 2 | Display and delete from empty list | Choice 6, then choice 3 (ID: 100) | Print message that list is empty without crashing | Printed list is empty and nothing to delete | Pass | LL_02_empty.png |
| 3 | Add borrower at beginning and display | Add IDs 101, 102 at end, then choice 2 (ID: 100, omer), then choice 6 | Add ID 100 as first node and display all 3 borrowers | Added successfully and displayed 3 borrowers starting with 100 | Pass | LL_03_add_display.png |
| 4 | Add duplicate borrower ID | Choice 1 with existing ID 101 (khaled) | Reject duplicate ID and show error | Printed error that borrower ID 101 already exists | Pass | LL_04_duplicate.png |
| 5 | Search for existing and non-existing ID | Choice 4 (ID: 101), then choice 4 (ID: 999) | Show borrower 101 details, and not found for 999 | Printed ID 101 details and Borrower not found for 999 | Pass | LL_05_search.png |
| 6 | Delete borrower from middle | Choice 3 (ID: 101), then choice 6 | Delete ID 101 and keep 100 linked to 102 | Deleted ID 101 and display showed remaining 2 borrowers | Pass | LL_06_delete.png |
| 7 | Enter invalid input and wrong choice | Enter "abc" for choice, then enter 9 | Ask for a valid number and reject choice 9 | Printed invalid input message, then invalid choice | Pass | LL_07_invalid.png |
| 8 | Update borrower details | Choice 5 (ID: 102, Sara Mohamed, 0199, 8000), then choice 6 | Update name, phone, and income for ID 102 | Printed Borrower updated and showed new data in display | Pass | LL_08_update.png |
