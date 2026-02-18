#include "social_graph.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char id[USER_ID_LEN];
    int index;
} User;

typedef struct {
    User users[MAX_USERS];
    int adj[MAX_USERS][MAX_USERS];
    int count;
} Graph;

static Graph g;

static int find_user(const char* id) {
    for (int i = 0; i < g.count; i++)
        if (strcmp(g.users[i].id, id) == 0) return i;
    return -1;
}

static int ensure_user(const char* id) {
    int idx = find_user(id);
    if (idx >= 0) return idx;
    if (g.count >= MAX_USERS) return -1;
    idx = g.count++;
    strncpy(g.users[idx].id, id, USER_ID_LEN - 1);
    g.users[idx].id[USER_ID_LEN - 1] = '\0';
    g.users[idx].index = idx;
    for (int i = 0; i < MAX_USERS; i++) {
        g.adj[idx][i] = 0;
        g.adj[i][idx] = 0;
    }
    return idx;
}

void graph_init(void) {
    memset(&g, 0, sizeof(g));
}

void graph_add_edge(const char* from, const char* to) {
    int u = ensure_user(from);
    int v = ensure_user(to);
    if (u >= 0 && v >= 0) g.adj[u][v] = 1;
}

void graph_remove_edge(const char* from, const char* to) {
    int u = find_user(from), v = find_user(to);
    if (u >= 0 && v >= 0) g.adj[u][v] = 0;
}

void graph_remove_user(const char* id) {
    int idx = find_user(id);
    if (idx < 0) return;
    int n = g.count;
    for (int i = idx; i < n - 1; i++) {
        g.users[i] = g.users[i + 1];
        g.users[i].index = i;
    }
    for (int i = 0; i < n; i++) {
        for (int j = idx; j < n - 1; j++)
            g.adj[i][j] = g.adj[i][j + 1];
        g.adj[i][n - 1] = 0;
    }
    for (int i = idx; i < n - 1; i++)
        for (int j = 0; j < n - 1; j++)
            g.adj[i][j] = g.adj[i + 1][j];
    for (int j = 0; j < n; j++)
        g.adj[n - 1][j] = 0;
    g.count--;
}

void graph_query_outgoing(const char* id) {
    int u = find_user(id);
    if (u < 0) {
        printf("Unknown or invalid user ID: %s\n", id);
        return;
    }
    printf("Users %s interacts with (outgoing): ", id);
    int first = 1;
    for (int v = 0; v < g.count; v++) {
        if (g.adj[u][v]) {
            if (!first) printf(", ");
            printf("%s", g.users[v].id);
            first = 0;
        }
    }
    if (first) printf("(none)");
    printf("\n");
}

void graph_query_incoming(const char* id) {
    int u = find_user(id);
    if (u < 0) {
        printf("Unknown or invalid user ID: %s\n", id);
        return;
    }
    printf("Users that interact with %s (incoming): ", id);
    int first = 1;
    for (int v = 0; v < g.count; v++) {
        if (g.adj[v][u]) {
            if (!first) printf(", ");
            printf("%s", g.users[v].id);
            first = 0;
        }
    }
    if (first) printf("(none)");
    printf("\n");
}

void graph_display_matrix(void) {
    if (g.count == 0) {
        printf("(empty graph)\n");
        return;
    }
    printf("\nAdjacency Matrix:\n      ");
    for (int i = 0; i < g.count; i++) printf("%-6s", g.users[i].id);
    printf("\n");
    for (int i = 0; i < g.count; i++) {
        printf("%-6s", g.users[i].id);
        for (int j = 0; j < g.count; j++)
            printf("%-6d", g.adj[i][j]);
        printf("\n");
    }
}

static void load_sample_data(void) {
    graph_add_edge("U101", "U102");
    graph_add_edge("U101", "U103");
    graph_add_edge("U102", "U104");
    graph_add_edge("U103", "U105");
    graph_add_edge("U104", "U105");
    graph_add_edge("U104", "U106");
    graph_add_edge("U105", "U107");
    graph_add_edge("U106", "U108");
}

int main(void) {
    graph_init();
    load_sample_data();

    printf("Social Event Management\n");
    printf("Commands: q <id>=query, m=matrix, a from to=add edge, r from to=remove edge, d <id>=delete user, quit=exit\n\n");

    graph_display_matrix();

    char line[256];
    while (1) {
        printf("\n> ");
        if (!fgets(line, sizeof(line), stdin)) break;
        char cmd[32], a[USER_ID_LEN], b[USER_ID_LEN];
        int n = sscanf(line, "%31s %15s %15s", cmd, a, b);
        if (n < 1) continue;

        if (strcmp(cmd, "quit") == 0) break;
        if (strcmp(cmd, "q") == 0) {
            if (n >= 2) {
                graph_query_outgoing(a);
                graph_query_incoming(a);
            } else printf("Usage: q <user_id>\n");
        } else if (strcmp(cmd, "m") == 0) {
            graph_display_matrix();
        } else if (strcmp(cmd, "a") == 0) {
            if (n >= 3) {
                graph_add_edge(a, b);
                printf("Added edge %s -> %s\n", a, b);
            } else printf("Usage: a <from> <to>\n");
        } else if (strcmp(cmd, "r") == 0) {
            if (n >= 3) {
                graph_remove_edge(a, b);
                printf("Removed edge %s -> %s\n", a, b);
            } else printf("Usage: r <from> <to>\n");
        } else if (strcmp(cmd, "d") == 0) {
            if (n >= 2) {
                graph_remove_user(a);
                printf("Removed user %s\n", a);
            } else printf("Usage: d <user_id>\n");
        } else {
            printf("Unknown command.\n");
        }
    }
    return 0;
}
