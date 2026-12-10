# Main Integration Test Cases (`main.cpp`)

| Test ID | Scenario & Type | Test Inputs | Expected Result | Actual Result | Outcome |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Main Menu Display<br>*(Normal)* | Run the program | Show main menu with options `1` to `15` and `0` | Full menu displayed cleanly | **Pass** |
| **TC-02** | Empty System Check<br>*(Edge Case)* | Choose `5`, `11`, and `13` while system is empty | Show empty-state messages without crashing | Printed empty list, no loans, and no decisions messages safely | **Pass** |
| **TC-03** | Invalid & Text Input<br>*(Exception)* | At `Choose:` enter `99`, then enter `abc` | Reject out-of-range numbers and letters without looping | Printed range/invalid input errors and returned to menu | **Pass** |
| **TC-04** | Add Borrower & Loan<br>*(Normal - E2E)* | Option `1`: `1001`, `ahmed`, `01117564937`, `5000`<br>Option `6`: `1001`, `501`, `1000`, `12`, `business` | Save borrower in Linked List, add loan `#501` to BST and Queue | Printed `"Borrower added."` and `"Loan #501 added to the review queue."` | **Pass** |
| **TC-05** | Duplicate Loan ID<br>*(Exception)* | Option `6` with Borrower `1001` and existing Loan `501` | Reject duplicate loan number | Printed `"Error: loan #501 already exists."` | **Pass** |
| **TC-06** | Review & Reject Loan<br>*(Normal)* | Option `7` (Review next), choose `2` (Reject) | Remove `#501` from Queue, update BST, and push to Stack | Loan `#501` dequeued, rejected, and recorded in stack | **Pass** |
| **TC-07** | BST & Stack Sync<br>*(Normal)* | Option `9` (Search `501`), Option `12` (Recent decisions) | Both BST and Stack show `Rejected` for `#501` | BST showed `Status: Rejected` and Stack top showed `Rejected` | **Pass** |
| **TC-08** | Undo Last Decision<br>*(Normal)* | Option `13` (Undo), then Option `9` (Search `501`) | Pop decision from Stack and revert `#501` to `Pending` in BST | Decision removed and BST search showed `Status: Pending` | **Pass** |
| **TC-09** | Sort Borrowers by Income<br>*(Normal)* | Add borrowers (`12000`, `3500`) alongside `5000`, choose `14` | Display borrowers sorted from highest to lowest income | Listed borrowers in order: `12000.00`, `5000.00`, `3500.00` | **Pass** |
| **TC-10** | Delete Loan & Search<br>*(Normal)* | Option `10` (Delete `502`), then Option `9` (Search `502`) | Remove `#502` from BST and show not found when searched | Loan `#502` deleted and search confirmed it no longer exists | **Pass** |
| **TC-11** | Delete Last Loan in BST<br>*(Edge Case)* | Delete last remaining loan (`501`), choose `11` and `15` | Delete single root node safely and reset loan count to `0` | Printed `"No loans recorded."` and Summary showed `Loans: 0` | **Pass** |
| **TC-12** | Exit Program<br>*(Normal)* | Choose `0` (Exit) | Close the program cleanly | Printed `"Goodbye."` and exited with code `0` | **Pass** |
