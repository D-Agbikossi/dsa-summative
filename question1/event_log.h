#ifndef EVENT_LOG_H
#define EVENT_LOG_H

#define MAX_EVENTS 20
#define MAX_EVENT_STR 128

/* Initialize the event list (call once at startup) */
void event_list_init(void);

/* Add event to the end of the list (oldest removed if buffer full) */
void event_add(const char* data);

/* Move cursor to next (newer) event. Returns 1 on success, 0 if already at newest */
int event_next(void);

/* Move cursor to previous (older) event. Returns 1 on success, 0 if already at oldest */
int event_prev(void);

/* Display current event at cursor */
void event_display_current(void);

/* Clear all events and free memory */
void event_clear(void);

/* Save session state to file */
void event_save_session(void);

/* Load session state from file (call after init) */
void event_load_session(void);

/* Run the interactive CLI loop (blocks until exit) */
void event_run(void);

#endif
