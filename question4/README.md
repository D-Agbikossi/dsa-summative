# Cloud Data Center - Network Routing Simulator

## Overview

A low-level network routing simulator in C for a large cloud data center where servers are interconnected through high-speed network links. Due to congestion, maintenance, or hardware limitations, latency between servers varies. The system helps administrators determine the minimum-latency path for a data packet from a source server to a target server using Dijkstra's algorithm.

## Network Topology

```
Server S1 --8-- Server S2
Server S1 --20-- Server S4
Server S2 --7-- Server S3
Server S3 --12-- Server S6
Server S4 --4-- Server S5
Server S5 --6-- Server S6
Server S2 --3-- Switch X
Switch X --5-- Server S5
```

## Key Features

- Weighted graph modeling with servers and switches as nodes
- Bidirectional network links with associated latency values
- Dijkstra's algorithm for minimum-latency path calculation
- Optimal routing path display (sequence of servers/switches)
- Total latency calculation and display
- Handles invalid or unknown server names gracefully
- Dynamic graph construction from network topology

## Operations Implemented

| Operation                    | Description                              |
|-----------------------------|------------------------------------------|
| `graph_init()`              | Initialize empty graph                   |
| `graph_add_edge(u, v, w)`  | Add bidirectional edge with weight       |
| `graph_add_node(name)`      | Add new server/switch node               |
| `dijkstra(src, dest)`      | Find shortest path using Dijkstra's       |
| `display_path(path)`        | Display the optimal routing path         |
| `get_latency(path)`         | Calculate total latency for path         |
| `find_node(name)`           | Find node index by name                  |
| `graph_free()`              | Free all allocated memory                |

## Data Structures Used

### Graph (Adjacency List)

- **Nodes**: Array of server/switch names
- **Adjacency List**: Linked list of edges with weights
- Each edge contains:
  - `dest` - destination node index
  - `weight` - latency value
  - `next` - next edge in list

### Priority Queue (Min-Heap)

Used for Dijkstra's algorithm implementation:
- `heap_insert()` - O(log n)
- `heap_extract()` - O(log n)
- Tracks visited nodes and distances

## Algorithms Implemented

- **Dijkstra's Algorithm**: 
  - Uses min-heap priority queue for O((V + E) log V) complexity
  - Finds shortest path from source to all vertices
  - Handles negative weights NOT supported (latency is always positive)

- **Graph Representation**: 
  - Adjacency list for efficient edge traversal
  - Bidirectional edges (undirected graph)

## Program Workflow

1. Start → Initialize graph
2. Add all servers and switches as nodes
3. Add all network links with latency values
4. Display network topology summary
5. Prompt for source and destination server
6. Run Dijkstra's algorithm
7. Display optimal path and total latency
8. Repeat or exit

## Sample Data

| From    | To      | Latency |
|---------|---------|---------|
| S1      | S2      | 8       |
| S1      | S4      | 20      |
| S2      | S3      | 7       |
| S3      | S6      | 12      |
| S4      | S5      | 4       |
| S5      | S6      | 6       |
| S2      | X       | 3       |
| X       | S5      | 5       |

## Sample Path Calculation

**From S1 to S6:**
- Path 1: S1 → S2 → S3 → S6 = 8 + 7 + 12 = 27
- Path 2: S1 → S2 → X → S5 → S6 = 8 + 3 + 5 + 6 = 22 ✓ (Optimal)
- Path 3: S1 → S4 → S5 → S6 = 20 + 4 + 6 = 30

## Commands

| Command        | Action                                      |
|---------------|---------------------------------------------|
| [source] [dest]| Find shortest path between two servers       |
| list           | Display all available servers/switches      |
| quit           | Exit the program                           |


## Compile & Run

```bash
gcc -o dijkstra dijkstra.c
./dijkstra
```

## Code Explanation

1. **Graph Structure** – Adjacency list with dynamic node and edge arrays.
2. **graph_add_edge()** – Adds bidirectional edges with given latency weight.
3. **dijkstra()** – Uses min-heap to find shortest path:
   - Initialize distances to infinity, source to 0
   - Extract minimum distance node, relax edges
   - Continue until destination reached or queue empty
4. **Path Reconstruction** – Maintain predecessor array to reconstruct path.
5. **display_path()** – Prints the optimal route from source to destination.

## Memory Management

- Graph nodes allocated dynamically
- Edge lists allocated per node
- Priority queue heap allocated for Dijkstra
- All memory properly freed on program exit

## Error Handling

- Invalid server name: Display error message with available servers
- No path exists: Display "No path available" message
- Source equals destination: Display "Already at destination"
- File I/O errors: Graceful error messages and exit
