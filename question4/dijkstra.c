#include "dijkstra.h"
#include <stdio.h>
#include <string.h>

#define INF 999999

typedef struct {
    char name[24];
    int index;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int adj[MAX_NODES][MAX_NODES];
    int count;
} Graph;

static Graph g;

static int find_node(const char* name) {
    for (int i = 0; i < g.count; i++)
        if (strcmp(g.nodes[i].name, name) == 0) return i;
    return -1;
}

static int ensure_node(const char* name) {
    int idx = find_node(name);
    if (idx >= 0) return idx;
    if (g.count >= MAX_NODES) return -1;
    idx = g.count++;
    strncpy(g.nodes[idx].name, name, 23);
    g.nodes[idx].name[23] = '\0';
    g.nodes[idx].index = idx;
    for (int i = 0; i < MAX_NODES; i++) g.adj[idx][i] = g.adj[i][idx] = 0;
    return idx;
}

void network_init(void) {
    memset(&g, 0, sizeof(g));
}

void network_add_edge(const char* a, const char* b, int latency) {
    int u = ensure_node(a), v = ensure_node(b);
    if (u >= 0 && v >= 0) {
        g.adj[u][v] = g.adj[v][u] = latency;
    }
}

void network_build_default(void) {
    network_add_edge("S1", "S2", 8);
    network_add_edge("S1", "S4", 20);
    network_add_edge("S2", "S3", 7);
    network_add_edge("S3", "S6", 12);
    network_add_edge("S4", "S5", 4);
    network_add_edge("S5", "S6", 6);
    network_add_edge("S2", "Switch X", 3);
    network_add_edge("Switch X", "S5", 5);
}

void dijkstra_shortest_path(const char* src_name, const char* dest_name) {
    int src = find_node(src_name);
    int dest = find_node(dest_name);
    if (src < 0) {
        printf("Invalid or unknown server: %s\n", src_name);
        return;
    }
    if (dest < 0) {
        printf("Invalid or unknown server: %s\n", dest_name);
        return;
    }

    int dist[MAX_NODES], prev[MAX_NODES], visited[MAX_NODES];
    for (int i = 0; i < g.count; i++) {
        dist[i] = INF;
        prev[i] = -1;
        visited[i] = 0;
    }
    dist[src] = 0;

    for (int step = 0; step < g.count; step++) {
        int u = -1, min_d = INF;
        for (int i = 0; i < g.count; i++)
            if (!visited[i] && dist[i] < min_d) {
                min_d = dist[i];
                u = i;
            }
        if (u < 0 || u == dest) break;
        visited[u] = 1;
        for (int v = 0; v < g.count; v++) {
            if (!visited[v] && g.adj[u][v] > 0) {
                int d = dist[u] + g.adj[u][v];
                if (d < dist[v]) {
                    dist[v] = d;
                    prev[v] = u;
                }
            }
        }
    }

    if (dist[dest] >= INF) {
        printf("No path from %s to %s.\n", src_name, dest_name);
        return;
    }

    int path[MAX_NODES], plen = 0;
    for (int v = dest; v >= 0; v = prev[v])
        path[plen++] = v;
    printf("Optimal routing path: ");
    for (int i = plen - 1; i >= 0; i--) {
        printf("%s", g.nodes[path[i]].name);
        if (i > 0) printf(" -> ");
    }
    printf("\nTotal latency: %d\n", dist[dest]);
}

int main(void) {
    network_init();
    network_build_default();

    printf("Network Routing Simulator - Dijkstra's Algorithm\n");
    printf("Network: S1, S2, S3, S4, S5, S6, Switch X\n");
    printf("Computing shortest path from S1 to S6...\n\n");

    dijkstra_shortest_path("S1", "S6");

    printf("\nInteractive mode. Enter: source destination (e.g. S1 S6), or 'quit'\n");
    char src[64], dest[64];
    while (1) {
        printf("> ");
        if (scanf("%63s", src) != 1) break;
        if (strcmp(src, "quit") == 0) break;
        if (scanf("%63s", dest) != 1) break;
        dijkstra_shortest_path(src, dest);
    }
    return 0;
}
