# Main Integration Test Cases (`main.cpp`)

All tests run on the real program (`Source_Code/main.cpp`). Screenshots are in `Screenshots/Main_Integration/`.

TC-13 to TC-30 and the `MAIN_06` screenshot were run with the help of an AI assistant (Claude), which ran the program in a terminal session and captured the screenshots. When a test needed more than one screen, its screenshots are numbered `_1`, `_2`, `_3` in order. The exact keystrokes for Parts 2, 3 and 4 are in `part2_input.txt`, `part3_input.txt` and `part4_input.txt`.

## Part 1: Core workflow

| Test ID | Scenario & Type | Test Inputs | Expected Result | Actual Result | Outcome | Screenshot |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Main Menu Display<br>*(Normal)* | Run the program | Show main menu with options `1` to `15` and `0` | Full menu displayed cleanly | **Pass** | `MAIN_01_menu.png` |
| **TC-02** | Empty System Check<br>*(Edge Case)* | Choose `5`, `11`, and `13` while system is empty | Show empty-state messages without crashing | Printed empty list, no loans, and no decisions messages safely | **Pass** | `MAIN_02_empty.png` |
| **TC-03** | Invalid & Text Input<br>*(Exception)* | At `Choose:` enter `99`, then enter `abc` | Reject out-of-range numbers and letters without looping | Printed range/invalid input errors and returned to menu | **Pass** | `MAIN_03_invalid_input.png` |
| **TC-04** | Add Borrower & Loan<br>*(Normal - E2E)* | Option `1`: `1001`, `ahmed`, `01117564937`, `5000`<br>Option `6`: `1001`, `501`, `1000`, `12`, `business` | Save borrower in Linked List, add loan `#501` to BST and Queue | Printed `"Borrower added."` and `"Loan #501 added to the review queue."` | **Pass** | `MAIN_04_register_apply.png` |
| **TC-05** | Duplicate Loan ID<br>*(Exception)* | Option `6` with Borrower `1001` and existing Loan `501` | Reject duplicate loan number | Printed `"Error: loan #501 already exists."` | **Pass** | `MAIN_05_duplicate.png` |
| **TC-06** | Review & Reject Loan<br>*(Normal)* | Option `7` (Review next), choose `2` (Reject) | Remove `#501` from Queue, update BST, and push to Stack | Loan `#501` dequeued, rejected, and recorded in stack | **Pass** | `MAIN_06_review_reject.png` |
| **TC-07** | BST & Stack Sync<br>*(Normal)* | Option `9` (Search `501`), Option `12` (Recent decisions) | Both BST and Stack show `Rejected` for `#501` | BST showed `Status: Rejected` and Stack top showed `Rejected` | **Pass** | `MAIN_07_verify_sync.png` |
| **TC-08** | Undo Last Decision<br>*(Normal)* | Option `13` (Undo), then Option `9` (Search `501`) | Pop decision from Stack and revert `#501` to `Pending` in BST | Decision removed and BST search showed `Status: Pending` | **Pass** | `MAIN_08_undo_decision.png` |
| **TC-09** | Sort Borrowers by Income<br>*(Normal)* | Add borrowers (`12000`, `3500`) alongside `5000`, choose `14` | Display borrowers sorted from highest to lowest income | Listed borrowers in order: `12000.00`, `5000.00`, `3500.00` | **Pass** | `MAIN_09_sort_search.png` |
| **TC-10** | Delete Loan & Search<br>*(Normal)* | Option `10` (Delete `502`), then Option `9` (Search `502`) | Remove `#502` from BST and show not found when searched | Loan `#502` deleted and search confirmed it no longer exists | **Pass** | `MAIN_10_delete_sync.png` |
| **TC-11** | Delete Last Loan in BST<br>*(Edge Case)* | Delete last remaining loan (`501`), choose `11` and `15` | Delete single root node safely and reset loan count to `0` | Printed `"No loans recorded."` and Summary showed `Loans: 0` | **Pass** | `MAIN_11_boundary_single.png` |
| **TC-12** | Exit Program<br>*(Normal)* | Choose `0` (Exit) | Close the program cleanly | Printed `"Goodbye."` and exited with code `0` | **Pass** | `MAIN_12_exit.png` |

## Part 2: Each structure, edge cases and synchronization

**Setup:** restart the program, then run TC-13 to TC-27 in order (each test uses the data from the ones before it).

| Test ID | Scenario & Type | Test Inputs | Expected Result | Actual Result | Outcome | Screenshot |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-13** | Empty Queue and Empty Searches<br>*(Edge Case)* | Choose `7`, then `8`, then `14`. Option `4` with ID `999`. Option `9` with loan `999` | `No applications waiting for review.` / `Queue is Empty` and `Applications waiting: 0` / `No borrowers to sort (list is empty).` / `Borrower ID 999 was not found.` / `Loan #999 was not found.` | Printed `No applications waiting for review.`, `Queue is Empty` with `Applications waiting: 0`, `No borrowers to sort (list is empty).`, `Borrower ID 999 was not found.` and `Loan #999 was not found.` No crash | **Pass** | `MAIN_13_empty_queue_search_1.png`<br>`MAIN_13_empty_queue_search_2.png` |
| **TC-14** | Add Four Borrowers<br>*(Normal)* | Option `1` four times: `1001, Ahmed Ali, 01012345678, 8000` / `1002, Sara Mohamed, 01198765432, 3000` / `1003, Omar Hassan, 01234567890, 15000` / `1004, Mona Adel, 01555555555, 5000` | `Borrower added.` four times (inserted at the end of the linked list) | Printed `Borrower added.` for all four borrowers | **Pass** | `MAIN_14_add_borrowers_1.png`<br>`MAIN_14_add_borrowers_2.png` |
| **TC-15** | Duplicate Borrower ID<br>*(Exception)* | Option `1` with ID `1001` | `Error: borrower ID 1001 already exists.` | Printed `Error: borrower ID 1001 already exists.` and went back to the menu | **Pass** | `MAIN_15_duplicate_borrower.png` |
| **TC-16** | Invalid Field Input<br>*(Exception)* | Option `1`, ID `1005`, name: press Enter (empty), then `Laila Samir`. Phone `01x`, then `01066666666`. Income `abc`, then `-5`, then `2000` | `This field can't be empty.` / `Phone must be 7 to 15 digits, numbers only.` / `Invalid input. Please enter a number.` / `Please enter an amount from 0.00 to 10000000.00.` / finally `Borrower added.` | Each wrong value was refused with its message and the program asked again. With valid values it printed `Borrower added.` | **Pass** | `MAIN_16_invalid_fields.png` |
| **TC-17** | Update Borrower<br>*(Normal)* | Option `2`, ID `1004`, `Mona A. Adel`, `01555555555`, `6000`, then option `5` | `Borrower updated.` and the list shows `Mona A. Adel` with income `6000.00` | Printed `Borrower updated.` and the list shows `Mona A. Adel` with income `6000.00` | **Pass** | `MAIN_17_update_borrower.png` |
| **TC-18** | Delete First and Last Node<br>*(Boundary)* | Option `3` with ID `1001` (head), option `3` with ID `1005` (last node), then option `5` | `Borrower deleted.` twice, then `Borrowers (3):` showing only `1002`, `1003`, `1004` | Printed `Borrower deleted.` twice. List shows `Borrowers (3):` with `1002`, `1003`, `1004` | **Pass** | `MAIN_18_delete_head_last.png` |
| **TC-19** | Queue FIFO Order<br>*(Normal)* | Option `6` four times: `1003, 50, 20000, 12, Shop stock` / `1002, 30, 30000, 6, Sewing machine` / `1004, 70, 10000, 10, Food cart` / `1003, 20, 5000, 5, Tools`. Then option `8` | `Loans waiting for review (front to rear): 50 30 70 20` and `Applications waiting: 4` | Each loan printed `added to the review queue.` Queue shows `50 30 70 20` and `Applications waiting: 4` | **Pass** | `MAIN_19_queue_fifo_1.png`<br>`MAIN_19_queue_fifo_2.png` |
| **TC-20** | BST Traversals<br>*(Normal)* | Option `11` three times, choosing `1`, then `2`, then `3` | Inorder: `20, 30, 50, 70` (sorted) / Preorder: `50, 30, 20, 70` / Postorder: `20, 30, 70, 50` | Inorder: `20, 30, 50, 70` / Preorder: `50, 30, 20, 70` / Postorder: `20, 30, 70, 50` | **Pass** | `MAIN_20_bst_traversals.png` |
| **TC-21** | Review First in Line and Approve<br>*(Integration)* | Option `7`, then `1` (Approve) | `Loan #50 taken from the review queue.` (first submitted is reviewed first), then `Decision for loan #50 (Approved) added to recent decisions.` | Printed `Loan #50 taken from the review queue.` then `Decision for loan #50 (Approved) added to recent decisions.` | **Pass** | `MAIN_21_review_approve.png` |
| **TC-22** | Affordability Warning and Reject<br>*(Integration)* | Option `7`, then `2` (Reject) | Loan `#30` shown with `Monthly installment: 5000.00` and `Warning: the installment is more than half the borrower's income.`, then `Decision for loan #30 (Rejected) added to recent decisions.` | Showed `Monthly installment: 5000.00` and the warning, then `Decision for loan #30 (Rejected) added to recent decisions.` | **Pass** | `MAIN_22_warning_reject.png` |
| **TC-23** | Stack LIFO Display<br>*(Normal)* | Option `12` | `Recent decisions (latest to oldest):` `#30 Rejected` first, then `#50 Approved` | Showed `#30 Rejected` first, then `#50 Approved` | **Pass** | `MAIN_23_stack_lifo.png` |
| **TC-24** | Linked List and BST in Sync<br>*(Integration)* | Option `4` with ID `1003` | `Active loans: 1`, and loans listed: `#20 Pending`, `#50 Approved` | Showed `Active loans: 1` with loans `#20 Pending` and `#50 Approved` | **Pass** | `MAIN_24_sync_borrower.png` |
| **TC-25** | Blocked Deletes Keep Records Consistent<br>*(Integration)* | Option `3` with ID `1003`. Option `10` with loan `70` | `Can't delete: borrower 1003 still has 2 loan(s).` / `Can't delete: loan #70 is still waiting for review.` | Printed `Can't delete: borrower 1003 still has 2 loan(s).` and `Can't delete: loan #70 is still waiting for review.` | **Pass** | `MAIN_25_blocked_deletes.png` |
| **TC-26** | Delete BST Root with Two Children (Loan Repaid)<br>*(Boundary / Integration)* | Option `10` with loan `50`, then option `11` choose `1`, then option `4` with ID `1003` | `Loan #50 deleted.` / inorder shows `20, 30, 70` / Omar now shows `Active loans: 0` | Printed `Loan #50 deleted.` Inorder now shows `20, 30, 70` and Omar shows `Active loans: 0` | **Pass** | `MAIN_26_delete_root.png` |
| **TC-27** | Undo Twice<br>*(Integration)* | Option `13`, option `13` again, then option `12`, then option `8` | `Undone: loan #30 is pending again.` / `Loan #50 no longer exists, removed from history.` / `No recent decisions.` / queue shows `70 20 30` (loan 30 back at the rear) | Printed `Undone: loan #30 is pending again.`, then `Loan #50 no longer exists, removed from history.`, then `No recent decisions.` Queue shows `70 20 30` | **Pass** | `MAIN_27_undo_twice.png` |

## Part 3: Loan limit

**Setup:** restart the program.

| Test ID | Scenario & Type | Test Inputs | Expected Result | Actual Result | Outcome | Screenshot |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-28** | Three Active Loans Limit<br>*(Business Rule)* | Option `1`: `2001, Big Earner, 01000000001, 100000`. Option `6` four times for borrower `2001` with loans `1`, `2`, `3`, `4` (each `10000`, `10` months). Option `7` + `1` three times, then option `7` again | Loans 1, 2 and 3 approved. Loan 4: `Borrower already has 3 active loans. Rejected automatically.` | Loans 1, 2 and 3 approved. Loan 4 printed `Borrower already has 3 active loans. Rejected automatically.` | **Pass** | `MAIN_28_loan_limit_1.png`<br>`MAIN_28_loan_limit_2.png`<br>`MAIN_28_loan_limit_3.png` |

## Part 4: Full capacity (fixed arrays)

**Setup:** in `queue.h` set `MAX_QUEUE = 3`, in `stack.h` set `MAX_DECISIONS = 3`, rebuild and restart. **Set both back to 100 after these two tests.**

| Test ID | Scenario & Type | Test Inputs | Expected Result | Actual Result | Outcome | Screenshot |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-29** | Queue Full<br>*(Boundary)* | Option `1`: `3001, Test Borrower, 01000000003, 100000`. Option `6` three times for borrower `3001` with loans `1`, `2`, `3` (each `1000`, `10` months). Then option `6` again | `The review queue is full. Review some applications first.` | Printed `The review queue is full. Review some applications first.` | **Pass** | `MAIN_29_queue_full_1.png`<br>`MAIN_29_queue_full_2.png` |
| **TC-30** | Stack Full<br>*(Boundary)* | Option `7` three times choosing `1`, `1`, `2`. Option `6`: borrower `3001`, loan `4`, `1000`, `10`, `D`. Then option `7`, then option `12` | `Decision history is full. Cannot review now.` and option `12` shows 3 decisions | Printed `Decision history is full. Cannot review now.` Option `12` showed loans `3`, `2`, `1` | **Pass** | `MAIN_30_stack_full_1.png`<br>`MAIN_30_stack_full_2.png` |
