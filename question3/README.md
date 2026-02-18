# Social Event Management - Directed Graph

## Overview

A tool for a social event platform that models user interactions (messages, likes, shares) as a directed graph. Each user is a node; each interaction is a one-way edge from sender to receiver.

## Key Features

- Directed graph with adjacency matrix (O(1) edge lookup)
- Query incoming and outgoing connections per user
- Dynamic add/remove of users and edges
- Graceful handling of unknown user IDs

## Operations Implemented

| Operation                     | Description                       |
|-------------------------------|-----------------------------------|
| `graph_init()`                | Initialize empty graph            |
| `graph_add_edge(from, to)`    | Add directed edge                 |
| `graph_remove_edge(from, to)` | Remove directed edge              |
| `graph_remove_user(id)`       | Remove user and all related edges |
| `graph_query_outgoing(id)`    | List users that id interacts with |
| `graph_query_incoming(id)`    | List users that interact with id  |
| `graph_display_matrix()`      | Print adjacency matrix            |

## Algorithms Implemented

- **Adjacency matrix**: 2D array for O(1) edge lookup
- **Graph traversal**: Linear scan of row (outgoing) or column (incoming) for O(n) query
- **User removal**: Shift matrix rows/columns to maintain index consistency

## Program Workflow

1. Start → Load sample interaction data (U101→U102, U101→U103, etc.)
2. Display adjacency matrix
3. Prompt for command (q, m, a, r, d, quit)
4. Execute: query user, display matrix, add/remove edge, or remove user
5. Repeat until user enters `quit`

## Sample Data (from problem)

| From  | To   |
|-------|------|
| U101  | U102 |
| U101  | U103 |
| U102  | U104 |
| U103  | U105 |
| U104  | U105 |
| U104  | U106 |
| U105  | U107 |
| U106  | U108 |

## Data Structure: Adjacency Matrix

- 2D array `adj[i][j]` = 1 if there is an edge from user i to user j
- Directed: `adj[i][j]` and `adj[j][i]` are independent
- Supports O(1) edge lookup and O(n) in/out-neighbor queries

## Commands

| Command     | Action                                       |
|-------------|----------------------------------------------|
| `q <id>`    | Query user: show outgoing and incoming edges |
| `m`         | Display adjacency matrix                     |
| `a from to` | Add directed edge                            |
| `r from to` | Remove directed edge                         |
| `d <id>`    | Remove user and all related edges            |
| `quit`      | Exit                                         |

## Sample Output (Excerpt)

```
Social Event Management - Directed Graph
Commands: q <id>=query, m=matrix, a from to=add edge, r from to=remove edge, d <id>=delete user, quit=exit

Adjacency Matrix:
      U101  U102  U103  U104  U105  U106  U107  U108
U101  0     1     1     0     0     0     0     0
U102  0     0     0     1     0     0     0     0
U103  0     0     0     0     1     0     0     0
...

> q U103
Users U103 interacts with (outgoing): U105
Users that interact with U103 (incoming): U101
```

## Compile & Run

```bash
gcc -o social_graph social_graph.c
./social_graph
```

## Code Explanation

1. **ensure_user()** – Add user if missing, return index in `users[]`.
2. **graph_add_edge(from, to)** – Set `adj[u][v] = 1` for user indices u, v.
3. **query_outgoing(id)** – For user u, print all v where `adj[u][v] == 1`.
4. **query_incoming(id)** – For user u, print all v where `adj[v][u] == 1`.
5. **display_matrix()** – Print `adj` with user IDs as row/column labels.
6. **graph_remove_user(id)** – Remove user and shift matrix to keep indices consistent.
