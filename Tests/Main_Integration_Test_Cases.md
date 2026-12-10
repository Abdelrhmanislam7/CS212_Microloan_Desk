# Main Integration Test Cases (`main.cpp`)

Testing the full workflow of the **Microloan Application Desk** across all four data structures (Linked List, Queue, Stack, and BST), including invalid inputs and edge cases.

### TC-01: Main Menu Display (Normal)
* **Input:** Run the program.
* **Expected:** Show the main menu with options `1` to `15` and `0` to exit.
* **Actual:** Printed `===== Microloan Application Desk =====` with all options clearly.
* **Result:** Pass

### TC-02: Operations on Empty System (Edge Case)
* **Input:** Choose `5` (Display borrowers), `11` (Display loans), and `13` (Undo) while the system is still empty.
* **Expected:** Show warning messages that lists/structures are empty without crashing.
* **Actual:** Printed `"No borrowers to display (list is empty)."`, `"No loans recorded."`, and `"No recent decisions."` safely.
* **Result:** Pass

### TC-03: Out-of-Range & Non-Numeric Inputs (Exception)
* **Input:** Enter `99` at `Choose:`, then enter `abc`.
* **Expected:** Reject invalid numbers and letters without getting stuck in an infinite loop.
* **Actual:** Printed `"Please enter a number from 0 to 15."` then `"Invalid input. Please enter a number."` and returned to the menu.
* **Result:** Pass

### TC-04: Add Borrower & Submit Loan (Normal - E2E)
* **Input:** 
  * Option `1`: ID `1001`, Name `ahmed`, Phone `01117564937`, Income `5000`
  * Option `6`: Borrower ID `1001`, Loan No `501`, Amount `1000`, Duration `12` months, Purpose `business`
* **Expected:** Save borrower in Linked List, add Loan `#501` to BST, and push it to the review Queue.
* **Actual:** Printed `"Borrower added."` and `"Loan #501 added to the review queue."`
* **Result:** Pass

### TC-05: Duplicate Loan Number Check (Exception)
* **Input:** Option `6` with Borrower ID `1001` and existing Loan No `501`.
* **Expected:** Reject the duplicate loan number since loan IDs must be unique in the BST.
* **Actual:** Printed `"Error: loan #501 already exists."`
* **Result:** Pass

### TC-06: Review & Reject Application (Normal)
* **Input:** Option `7` (Review next application), then select `2` (Reject) for Loan `#501`.
* **Expected:** Remove Loan `#501` from the Queue, update its status in the BST, and push the decision to the Stack.
* **Actual:** Loan `#501` was dequeued, marked as rejected, and added to recent decisions.
* **Result:** Pass

### TC-07: Check Sync Between BST & Stack (Normal)
* **Input:** Option `9` (Search loan `501`) and Option `12` (Show recent decisions).
* **Expected:** Both the BST and the Stack top should show `Rejected` for Loan `#501`.
* **Actual:** BST showed `Status: Rejected` and Stack showed `Loan #501 | Borrower ID: 1001 | Rejected`.
* **Result:** Pass

### TC-08: Undo Last Decision (Normal)
* **Input:** Option `13` (Undo last decision), then Option `9` (Search loan `501`).
* **Expected:** Pop the decision from the Stack and revert Loan `#501` back to `Pending` in the BST.
* **Actual:** Decision was removed from the Stack, and searching `#501` in BST showed `Status: Pending`.
* **Result:** Pass

### TC-09: Sort Borrowers by Monthly Income (Normal)
* **Input:** Add borrowers with incomes `12000` and `3500` alongside `5000`, then choose `14` (Borrowers sorted by income).
* **Expected:** Display all borrowers sorted from highest to lowest income.
* **Actual:** Listed borrowers in order: `12000.00`, `5000.00`, `3500.00`.
* **Result:** Pass

### TC-10: Delete Loan & Search Check (Normal)
* **Input:** Option `10` (Delete loan `502`), then Option `9` (Search loan `502`).
* **Expected:** Remove Loan `#502` from the BST and return a not-found message when searched again.
* **Actual:** Loan `#502` was deleted and search confirmed it no longer exists.
* **Result:** Pass

### TC-11: Delete Last Remaining Loan in BST (Edge Case)
* **Input:** Option `10` to delete the only remaining loan (`501`), then choose `11` (Display all loans) and `15` (Summary).
* **Expected:** Delete the single root node safely and reset the active loan count to `0`.
* **Actual:** Printed `"No loans recorded."` and Summary displayed `Loans: 0`.
* **Result:** Pass

### TC-12: Exit Program (Normal)
* **Input:** Choose `0` (Exit).
* **Expected:** Close the program cleanly.
* **Actual:** Printed `"Goodbye."` and exited with code `0`.
* **Result:** Pass
