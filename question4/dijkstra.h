#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#define MAX_NODES 32

/* Initialize/reset the network graph */
void network_init(void);

/* Add bidirectional edge with latency (weight) */
void network_add_edge(const char* a, const char* b, int latency);

/* Build the default network from the problem specification */
void network_build_default(void);

/* Compute and print shortest path from src to dest using Dijkstra's algorithm.
   Handles invalid/unknown node names gracefully. */
void dijkstra_shortest_path(const char* src, const char* dest);

#endif
