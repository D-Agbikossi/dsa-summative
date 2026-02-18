# Command Authorization Simulator

## Overview

A command authorization simulator in C for an industrial control terminal used in a manufacturing plant. The system maintains a secure file containing a list of approved control commands (e.g., START_UP, STOP_CONVEYOR, RESET_ALARM, etc.). All commands are case-sensitive and must be entered exactly to be executed.

## Key Features

- Binary Search Tree (BST) storage for approved commands for efficient lookup
- Exact command matching with confirmation message
- Near-match suggestions for minor typos using edit distance or prefix similarity
- Unrecognized command logging to a review file
- Support for up to 40 approved commands
- Case-sensitive command verification
- Proper memory allocation and deallocation

## Operations Implemented

| Operation                 | Description                                          |
|---------------------------|------------------------------------------------------|
| `bst_init()`              | Initialize empty BST                                 |
| `load_commands(filename)` | Load approved commands from file into BST            |
| `command_verify(input)`   | Verify if command matches exactly                    |
| `suggest_closest(input)`  | Find closest valid command for minor typos           |
| `log_rejected(input)`     | Log unrecognized commands to review file             |
| `bst_insert(command)`     | Insert command into BST                              |
| `bst_search(command)`     | Search for exact command match                       |
| `bst_free()`              | Free all allocated memory                            |

## Data Structures Used

### Binary Search Tree (BST)

Each node in the BST contains:
- `command` - string containing the approved command
- `left` - pointer to left child (alphabetically smaller)
- `right` - pointer to right child (alphabetically larger)

The BST is organized to allow fast O(log n) lookup for command verification.

## Algorithms Implemented

- **BST Insertion**: O(log n) average case for loading commands
- **BST Search**: O(log n) for exact match verification
- **Edit Distance**: Levenshtein distance algorithm for typo detection
- **Prefix Matching**: Similarity-based suggestion for near matches

## Program Workflow

1. Start → Load approved commands from `approved_commands.txt`
2. Build BST with all approved commands
3. Display welcome message and prompt for command
4. Operator enters a command
5. System checks for exact match:
   - Exact match → Display confirmation and execute
   - Near match → Suggest closest valid command
   - Unrecognized → Log to `rejected_review.txt`
6. Repeat until exit command

## Sample Data

Approved commands (stored in approved_commands.txt):
```
START_UP
STOP_CONVEYOR
RESET_ALARM
EMERGENCY_STOP
CALIBRATE_SENSOR
DIAGNOSTIC_MODE
MAINTENANCE_MODE
SYSTEM_STATUS
CLEAR_ERRORS
```

## Commands

| Command             | Action                                            |
|---------------------|---------------------------------------------------|
| [any valid command] | Execute if exact match found                      |
| [typo]              | Suggest closest valid command                     |
| [invalid command]   | Log to rejected_review.txt                        |
| quit                | Exit the program                                  |

## Sample Output (Excerpt)

```
Command Authorization Simulator
Loading approved commands from approved_commands.txt...
5 commands loaded into BST.

Enter a command: START_UP
✓ Command accepted: START_UP

Enter a command: STRT_UP
✗ Unrecognized. Did you mean: START_UP

Enter a command: STOP_CONVEYOR
✓ Command accepted: STOP_CONVEYOR

Enter a command: SHUTDOWN
✗ Unrecognized command logged to rejected_review.txt

Enter a command: quit
System terminated.
```

## Compile & Run

```bash
gcc -o command_auth command_auth.c
./command_auth
```

Make sure `approved_commands.txt` exists with the list of approved commands.

## Code Explanation

1. **BST Node Structure** – Each node holds a command string and left/right pointers.
2. **load_commands()** – Opens the command file, reads each line, inserts into BST.
3. **command_verify()** – Searches BST for exact match; returns result.
4. **suggest_closest()** – Uses edit distance to find the closest matching command.
5. **log_rejected()** – Opens/creates rejected_review.txt, appends unrecognized commands.
6. **bst_free()** – Post-order traversal to free all allocated nodes.

## Memory Management

- Each BST node is dynamically allocated using `malloc()`
- All nodes are properly freed using `bst_free()` on program exit
- Command strings are copied using `strdup()` and freed appropriately

## Error Handling

- File not found: Display error message, continue with empty BST
- Invalid input: Prompt for retry
- Memory allocation failure: Display error and exit gracefully
