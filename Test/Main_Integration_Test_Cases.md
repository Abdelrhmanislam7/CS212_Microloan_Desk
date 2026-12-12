# Main Integration Test Cases (`main.cpp`)

All tests run on the real program (`Source_Code/main.cpp`). Screenshots are in the `Screenshots/` folder.

TC-13 to TC-22 and the `MAIN_06` screenshot were run with the help of an AI assistant (Claude), which ran the program in a terminal session and captured the screenshots. When a test needed more than one screen, its screenshots are numbered `_1`, `_2`, `_3` in order. The exact keystrokes for Parts 2 and 3 are in `part2_input.txt` and `part3_input.txt`.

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

**Setup:** restart the program, then run TC-13 to TC-20 in order. Each test uses the data from the ones before it. Steps marked *Setup* are needed for later tests but are not part of the screenshot.

| Test ID | Scenario & Type | Test Inputs | Expected Result | Actual Result | Outcome | Screenshot |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-13** | Empty Queue and Empty Searches<br>*(Edge Case)* | Choose `7`, then `8`, then `14`. Option `4` with ID `999`. Option `9` with loan `999` | `No applications waiting for review.` / `Queue is Empty` and `Applications waiting: 0` / `No borrowers to sort (list is empty).` / `Borrower ID 999 was not found.` / `Loan #999 was not found.` | Printed `No applications waiting for review.`, `Queue is Empty` with `Applications waiting: 0`, `No borrowers to sort (list is empty).`, `Borrower ID 999 was not found.` and `Loan #999 was not found.` No crash | **Pass** | `MAIN_13_empty_queue_search_1.png`<br>`MAIN_13_empty_queue_search_2.png` |
| **TC-14** | Update Borrower<br>*(Normal)* | *Setup (not in screenshot):* option `1` five times: `1001, Ahmed Ali, 01012345678, 8000` / `1002, Sara Mohamed, 01198765432, 3000` / `1003, Omar Hassan, 01234567890, 15000` / `1004, Mona Adel, 01555555555, 5000` / `1005, Laila Samir, 01066666666, 2000`.<br>*Test:* option `2`, ID `1004`, `Mona A. Adel`, `01555555555`, `6000`, then option `5` | `Borrower updated.` and the list shows `Mona A. Adel` with income `6000.00` | Printed `Borrower updated.` and the list shows `Mona A. Adel` with income `6000.00` | **Pass** | `MAIN_14_update_borrower.png` |
| **TC-15** | Delete First and Last Node<br>*(Boundary)* | Option `3` with ID `1001` (head), option `3` with ID `1005` (last node), then option `5` | `Borrower deleted.` twice, then `Borrowers (3):` showing only `1002`, `1003`, `1004` | Printed `Borrower deleted.` twice. List shows `Borrowers (3):` with `1002`, `1003`, `1004` | **Pass** | `MAIN_15_delete_head_last.png` |
| **TC-16** | Queue FIFO Order<br>*(Normal)* | Option `6` four times: `1003, 50, 20000, 12, Shop stock` / `1002, 30, 30000, 6, Sewing machine` / `1004, 70, 10000, 10, Food cart` / `1003, 20, 5000, 5, Tools`. Then option `8` | `Loans waiting for review (front to rear): 50 30 70 20` and `Applications waiting: 4` | Each loan printed `added to the review queue.` Queue shows `50 30 70 20` and `Applications waiting: 4` | **Pass** | `MAIN_16_queue_fifo_1.png`<br>`MAIN_16_queue_fifo_2.png` |
| **TC-17** | BST Traversals<br>*(Normal)* | Option `11` three times, choosing `1`, then `2`, then `3` | Inorder: `20, 30, 50, 70` (sorted) / Preorder: `50, 30, 20, 70` / Postorder: `20, 30, 70, 50` | Inorder: `20, 30, 50, 70` / Preorder: `50, 30, 20, 70` / Postorder: `20, 30, 70, 50` | **Pass** | `MAIN_17_bst_traversals.png` |
| **TC-18** | Affordability Warning and Reject<br>*(Integration)* | *Setup (not in screenshot):* option `7`, then `1` (approves loan `#50`, first in line).<br>*Test:* option `7`, then `2` (Reject) | Loan `#30` shown with `Monthly installment: 5000.00` and `Warning: the installment is more than half the borrower's income.`, then `Decision for loan #30 (Rejected) added to recent decisions.` | Showed `Monthly installment: 5000.00` and the warning, then `Decision for loan #30 (Rejected) added to recent decisions.` | **Pass** | `MAIN_18_warning_reject.png` |
| **TC-19** | Stack LIFO Display<br>*(Normal)* | Option `12` | `Recent decisions (latest to oldest):` `#30 Rejected` first, then `#50 Approved` | Showed `#30 Rejected` first, then `#50 Approved` | **Pass** | `MAIN_19_stack_lifo.png` |
| **TC-20** | Blocked Deletes Keep Records Consistent<br>*(Integration)* | Option `3` with ID `1003`. Option `10` with loan `70` | `Can't delete: borrower 1003 still has 2 loan(s).` / `Can't delete: loan #70 is still waiting for review.` | Printed `Can't delete: borrower 1003 still has 2 loan(s).` and `Can't delete: loan #70 is still waiting for review.` | **Pass** | `MAIN_20_blocked_deletes.png` |

## Part 3: Full capacity (fixed arrays)

**Setup:** in `queue.h` set `MAX_QUEUE = 3`, in `stack.h` set `MAX_DECISIONS = 3`, rebuild and restart. **Set both back to 100 after these two tests.**

| Test ID | Scenario & Type | Test Inputs | Expected Result | Actual Result | Outcome | Screenshot |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **TC-21** | Queue Full<br>*(Boundary)* | Option `1`: `3001, Test Borrower, 01000000003, 100000`. Option `6` three times for borrower `3001` with loans `1`, `2`, `3` (each `1000`, `10` months). Then option `6` again | `The review queue is full. Review some applications first.` | Printed `The review queue is full. Review some applications first.` | **Pass** | `MAIN_21_queue_full_1.png`<br>`MAIN_21_queue_full_2.png` |
| **TC-22** | Stack Full<br>*(Boundary)* | Option `7` three times choosing `1`, `1`, `2`. Option `6`: borrower `3001`, loan `4`, `1000`, `10`, `D`. Then option `7`, then option `12` | `Decision history is full. Cannot review now.` and option `12` shows 3 decisions | Printed `Decision history is full. Cannot review now.` Option `12` showed loans `3`, `2`, `1` | **Pass** | `MAIN_22_stack_full_1.png`<br>`MAIN_22_stack_full_2.png` |
