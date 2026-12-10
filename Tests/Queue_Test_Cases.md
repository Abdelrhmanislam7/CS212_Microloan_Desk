# Queue Test Cases

| Test Input | Expected Result | Actual Result | Outcome |
| :--- | :--- | :--- | :---: |
| Run the program | Show menu options 1 to 7 and 0 to exit | Displayed `Loan Review Queue` menu with options `1`–`7` and `0. Exit` | Pass |
| Choices `2`, `3`, `4`, `5`, then `6` on empty queue | Handle empty queue operations and report empty status | Printed `Queue is Empty (Underflow)` for `2`, `Queue is Empty` for `3`, `4`, `5`, and `Queue Size: 0 \| Empty: Yes \| Full: No` for `6` | Pass |
| Choice `1` three times with Loan No: `101`, `102`, `103` | Enqueue 3 loans in order onto the queue | Added loans `#101`, `#102`, and `#103` with confirmation messages | Pass |
| Choice `1` with duplicate `102`, then choice `1` with `-5` | Reject duplicate loan number and invalid negative loan number | Printed `Error: loan #102 is already in the queue.` and `Invalid loan number.` | Pass |
| Choice `5`, then choice `6` | Display loans from front to rear and show queue status | Displayed `Loans waiting for review (front to rear): 102 103`, then `Queue Size: 2 \| Empty: No \| Full: No` | Pass |
| Choice `3`, then choice `4` | View front loan and rear loan without removing them | Printed `Front Loan: #102` and `Rear Loan: #103` | Pass |
| Choice `2`, then choice `5` | Dequeue front loan (FIFO) and display remaining loans | Removed `Loan #101 taken from the review queue.` and displayed `102 103` | Pass |
| Choice `2` twice (`102`, `103`), then choice `6` | Dequeue remaining loans and confirm empty queue | Removed `#102` then `#103`, then printed `Queue Size: 0 \| Empty: Yes \| Full: No` | Pass |
