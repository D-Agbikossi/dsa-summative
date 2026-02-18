#ifndef COMMAND_AUTH_H
#define COMMAND_AUTH_H

#define MAX_CMD_LEN 64
#define MAX_COMMANDS 40

/* Load approved commands from file. Returns number loaded, or 0 on error */
int command_load(const char* path);

/* Validate input: returns 1 if exact match, 0 otherwise.
   If exact match: *suggestion is NULL.
   If near match: *suggestion points to suggested command (caller must not free).
   If unrecognized: *suggestion is NULL. */
int command_validate(const char* input, const char** suggestion);

/* Execute a validated command (placeholder - prints confirmation) */
void command_execute(const char* cmd);

/* Log rejected command to review file */
void command_log_rejected(const char* cmd);

/* Free internal BST and cleanup. Call before exit. */
void command_cleanup(void);

#endif
