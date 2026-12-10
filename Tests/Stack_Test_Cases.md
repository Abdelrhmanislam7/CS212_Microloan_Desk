# Stack Test Cases

| ID | Type | Test Input | Expected Result | Actual Result | Outcome |
| :--- | :--- | :--- | :--- | :--- | :---: |
| TC1 | Normal | Run the program | Show stack menu | Displayed options 1 to 5 and 0 to exit | Pass |
| TC2 | Edge | Choices `2` and `4` on empty stack | Show empty stack messages | Printed `Stack Underflow! No recent decisions.` and `No recent decisions.` | Pass |
| TC3 | Normal | Choice `1` with loans `101`, `102`, `103`, borrower IDs `1001`, `1002`, `1003`, and statuses Approved, Rejected, Approved | Add 3 decisions to the stack | Added all 3 decisions successfully | Pass |
| TC4 | Exception | Choice `1` with loan `104`, borrower ID `1004`, status `Pending`, then choice `9` | Reject invalid status and invalid choice | Printed `Invalid status! Use Approved or Rejected.` and `Invalid choice! Try again.` | Pass |
| TC5 | Normal | Choices `4` and `5` | Display decisions from latest to oldest and show stack size | Displayed `103`, `102`, `101` and `Stack Size: 3 \| Empty: No` | Pass |
| TC6 | Normal | Choice `3` | Show latest decision without removing it | Displayed loan `#103`, borrower ID `1003`, Approved | Pass |
| TC7 | Normal | Choice `2`, then choice `4` | Remove latest decision (LIFO) and display remaining decisions | Removed loan `#103` and displayed `102`, `101` | Pass |
| TC8 | Edge | Choice `2` twice, then choice `5` | Remove remaining decisions and confirm empty stack | Removed `#102` and `#101`, then printed `Stack Size: 0 \| Empty: Yes` | Pass |
