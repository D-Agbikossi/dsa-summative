#ifndef SOCIAL_GRAPH_H
#define SOCIAL_GRAPH_H

#define MAX_USERS 64
#define USER_ID_LEN 16

/* Initialize or reset the graph (clears all users and edges) */
void graph_init(void);

/* Add directed edge: from -> to */
void graph_add_edge(const char* from, const char* to);

/* Remove directed edge */
void graph_remove_edge(const char* from, const char* to);

/* Remove user and all related edges */
void graph_remove_user(const char* id);

/* Query and print: users that 'id' interacts with (outgoing) */
void graph_query_outgoing(const char* id);

/* Query and print: users that interact with 'id' (incoming) */
void graph_query_incoming(const char* id);

/* Display adjacency matrix to stdout */
void graph_display_matrix(void);

#endif
