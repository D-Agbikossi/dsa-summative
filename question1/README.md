# Smart Energy Meter Gateway - Event History Log

## Overview

A firmware simulation for a smart energy meter gateway in a residential micro-grid. The gateway maintains an event history using a doubly linked list, allowing operators to navigate forward and backward through metering events (power, voltage, frequency, faults) while new events continue to arrive.

## Key Features

- Fixed-size buffer (max 20 events) with FIFO eviction
- Bidirectional navigation (next/previous) via cursor
- Live event display mode with pause capability
- Session persistence (save on exit, restore on startup)
- All memory properly allocated and freed

## Operations Implemented

| Operation                 | Description                                        |
|---------------------------|----------------------------------------------------|
| `event_list_init()`       | Initialize empty event list                        |
| `event_add()`             | Append event to tail; remove oldest if buffer full |
| `event_next()`            | Move cursor to next (newer) event                  |
| `event_prev()`            | Move cursor to previous (older) event              |
| `event_display_current()` | Print current event at cursor                      |
| `event_clear()`           | Remove all events, free memory                     |
| `event_save_session()`    | Write session to file                              |
| `event_load_session()`    | Restore session from file                          |
| `event_run()`             | Run interactive CLI loop                           |

## Algorithms Implemented

- **Doubly linked list operations**: O(1) insert at tail, O(1) remove from head, O(1) cursor navigation
- **FIFO eviction**: When count ≥ 20, unlink head before inserting new node

## Program Workflow

1. Start → Initialize list, load session (if exists)
2. Add initial events if empty
3. Display current event, prompt for command
4. Process command (n, p, r, h, x, c)
5. If live mode (r): simulate new meter events periodically
6. On `x`: save session to file, exit

## Data Structure Used 

A doubly linked list was used to store and structure all the data.

Each event is stored in a node with:
- `prev` / `next` pointers for bidirectional traversal
- `id`, `timestamp`, `data` (event payload)
- The list has `head` (oldest), `tail` (newest), and `cursor` (current position)

## Memory Management

- **Fixed-size buffer**: Maximum 20 events
- When full, the oldest event is removed before adding a new one (FIFO eviction)
- All nodes are `malloc`'d and `free`'d properly

## Commands

| Command | Action                                                     |
|---------|------------------------------------------------------------|
| `n`     | Move to next (newer) event                                 |
| `p`     | Move to previous (older) event                             |
| `r`     | Start live event display (new events shown as they arrive) |
| `h`     | Pause live display (collection continues)                  |
| `x`     | Terminate and save session to `session_state.txt`          |
| `c`     | Clear all events and free memory                           |

## Session Persistence

On `x`, the program saves:
- Event count and next ID
- All event data (id, timestamp, content)
- Cursor position

On startup, it loads from `session_state.txt` if present.

## Sample Output (Excerpt)

```
Smart Energy Meter Gateway - Event History
Commands: n=next, p=prev, r=live, h=halt live, x=exit, c=clear
Buffer: max 20 events. Cursor starts at oldest.

[1] 20:04:41 | Power: 1150 W
> n
[2] 20:04:41 | Voltage: 220 V
> p
[1] 20:04:41 | Power: 1150 W
> x
Session saved to session_state.txt
System terminated safely.
```

## Compile & Run

```bash
gcc -o event_log main.c event_log.c
./event_log
```

## Code Explanation

1. **Event structure** – Each node holds an event with prev/next links.
2. **event_add()** – Appends to tail; if count ≥ 20, calls `remove_oldest()` first.
3. **event_next() / event_prev()** – Move cursor along next/prev pointers.
4. **remove_oldest()** – Unlinks head, updates cursor if it pointed there, frees the node.
5. **event_save_session() / event_load_session()** – Serialize/deserialize list to file.
