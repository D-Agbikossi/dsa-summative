#include "command_auth.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define APPROVED_FILE "approved_commands.txt"
#define REVIEW_FILE "rejected_review.txt"

typedef struct BSTNode {
    char command[MAX_CMD_LEN];
    struct BSTNode* left;
    struct BSTNode* right;
} BSTNode;

static BSTNode* g_root = NULL;
static int g_count = 0;
static char g_suggestion_buf[MAX_CMD_LEN];

static BSTNode* create_node(const char* cmd) {
    BSTNode* n = (BSTNode*)malloc(sizeof(BSTNode));
    if (!n) return NULL;
    strncpy(n->command, cmd, MAX_CMD_LEN - 1);
    n->command[MAX_CMD_LEN - 1] = '\0';
    n->left = n->right = NULL;
    return n;
}

static BSTNode* bst_insert(BSTNode* root, const char* cmd) {
    if (!root) return create_node(cmd);
    int cmp = strcmp(cmd, root->command);
    if (cmp < 0)
        root->left = bst_insert(root->left, cmd);
    else if (cmp > 0)
        root->right = bst_insert(root->right, cmd);
    return root;
}

static BSTNode* bst_search(BSTNode* root, const char* cmd) {
    if (!root) return NULL;
    int cmp = strcmp(cmd, root->command);
    if (cmp == 0) return root;
    if (cmp < 0) return bst_search(root->left, cmd);
    return bst_search(root->right, cmd);
}

static int edit_distance(const char* a, const char* b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    int cols = lb + 1;
    int* dp = (int*)malloc((size_t)(la + 1) * (lb + 1) * sizeof(int));
    if (!dp) return 999;
    for (int i = 0; i <= la; i++) dp[i * cols + 0] = i;
    for (int j = 0; j <= lb; j++) dp[0 * cols + j] = j;
    for (int i = 1; i <= la; i++) {
        for (int j = 1; j <= lb; j++) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            int m = dp[(i - 1) * cols + j] + 1;
            if (dp[i * cols + (j - 1)] + 1 < m) m = dp[i * cols + (j - 1)] + 1;
            if (dp[(i - 1) * cols + (j - 1)] + cost < m) m = dp[(i - 1) * cols + (j - 1)] + cost;
            dp[i * cols + j] = m;
        }
    }
    int r = dp[la * cols + lb];
    free(dp);
    return r;
}

static void find_closest(BSTNode* root, const char* cmd, char* best, int* best_dist) {
    if (!root) return;
    find_closest(root->left, cmd, best, best_dist);
    int d = edit_distance(cmd, root->command);
    if (d < *best_dist) {
        *best_dist = d;
        strncpy(best, root->command, MAX_CMD_LEN - 1);
        best[MAX_CMD_LEN - 1] = '\0';
    }
    find_closest(root->right, cmd, best, best_dist);
}

static void bst_free(BSTNode* root) {
    if (!root) return;
    bst_free(root->left);
    bst_free(root->right);
    free(root);
}

int command_load(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) {
        printf("Error: Cannot open %s\n", path);
        return 0;
    }
    char line[MAX_CMD_LEN];
    g_count = 0;
    command_cleanup();
    while (fgets(line, sizeof(line), f) && g_count < MAX_COMMANDS) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') line[--len] = '\0';
        if (len == 0) continue;
        g_root = bst_insert(g_root, line);
        g_count++;
    }
    fclose(f);
    return g_count;
}

int command_validate(const char* input, const char** suggestion) {
    *suggestion = NULL;
    BSTNode* found = bst_search(g_root, input);
    if (found) return 1;
    g_suggestion_buf[0] = '\0';
    int best_dist = 999;
    find_closest(g_root, input, g_suggestion_buf, &best_dist);
    if (best_dist <= 3 && g_suggestion_buf[0]) {
        *suggestion = g_suggestion_buf;
    }
    return 0;
}

void command_execute(const char* cmd) {
    printf("  >> EXECUTED: %s\n", cmd);
    printf("  >> Confirmation: Command '%s' completed successfully.\n", cmd);
}

void command_log_rejected(const char* cmd) {
    FILE* f = fopen(REVIEW_FILE, "a");
    if (f) {
        fprintf(f, "REJECTED: %s\n", cmd);
        fclose(f);
    }
}

void command_cleanup(void) {
    bst_free(g_root);
    g_root = NULL;
    g_count = 0;
}

int main(void) {
    printf("Command Authorization Simulator\n");
    printf("Loading approved commands from %s...\n", APPROVED_FILE);

    if (command_load(APPROVED_FILE) == 0) {
        printf("Creating sample approved_commands.txt...\n");
        FILE* f = fopen(APPROVED_FILE, "w");
        if (f) {
            fprintf(f, "START_UP\nSTOP_CONVEYOR\nRESET_ALARM\nEMERGENCY_STOP\n");
            fprintf(f, "START_CONVEYOR\nPAUSE_LINE\nRESUME_LINE\nSTATUS_REPORT\n");
            fprintf(f, "CALIBRATE_SENSOR\nMAINTENANCE_MODE\nSHUTDOWN\n");
            fclose(f);
            command_load(APPROVED_FILE);
        }
    }

    printf("Loaded %d commands. Enter commands (case-sensitive). 'quit' to exit.\n\n", g_count);

    char input[MAX_CMD_LEN];
    while (1) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) break;
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') input[--len] = '\0';
        if (len == 0) continue;
        if (strcmp(input, "quit") == 0) break;

        const char* suggestion = NULL;
        if (command_validate(input, &suggestion)) {
            printf("Exact match found.\n");
            command_execute(input);
        } else if (suggestion) {
            printf("Unrecognized. Did you mean: %s ?\n", suggestion);
        } else {
            printf("Unrecognized command. Rejected and logged.\n");
            command_log_rejected(input);
        }
    }

    command_cleanup();
    printf("Goodbye.\n");
    return 0;
}
