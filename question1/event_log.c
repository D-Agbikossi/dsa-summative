#include "event_log.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SESSION_FILE "session_state.txt"

/* Structure for doubly linked list node */
typedef struct Event {
    int id;
    char data[MAX_EVENT_STR];
    time_t timestamp;
    struct Event* prev;
    struct Event* next;
} Event;

/* History list structure */
typedef struct EventList {
    Event* head;
    Event* tail;
    Event* cursor;
    int count;
    int next_id;
} EventList;

static EventList* g_list = NULL;
static int g_live_display = 0;
static int g_running = 1;

static Event* create_event(const char* data) {
    Event* e = (Event*)malloc(sizeof(Event));
    if (!e) return NULL;
    e->id = 0;
    strncpy(e->data, data, MAX_EVENT_STR - 1);
    e->data[MAX_EVENT_STR - 1] = '\0';
    e->timestamp = time(NULL);
    e->prev = NULL;
    e->next = NULL;
    return e;
}

static void remove_oldest(void) {
    if (!g_list || !g_list->head) return;
    Event* old = g_list->head;
    g_list->head = old->next;
    if (g_list->head)
        g_list->head->prev = NULL;
    else
        g_list->tail = NULL;
    if (g_list->cursor == old)
        g_list->cursor = g_list->head;
    free(old);
    g_list->count--;
}

void event_list_init(void) {
    if (g_list) return;
    g_list = (EventList*)calloc(1, sizeof(EventList));
    if (!g_list) {
        fprintf(stderr, "Failed to allocate event list\n");
        exit(1);
    }
    g_list->head = NULL;
    g_list->tail = NULL;
    g_list->cursor = NULL;
    g_list->count = 0;
    g_list->next_id = 1;
}

void event_add(const char* data) {
    if (!g_list) event_list_init();
    if (g_list->count >= MAX_EVENTS)
        remove_oldest();
    Event* e = create_event(data);
    if (!e) return;
    e->id = g_list->next_id++;
    if (!g_list->tail) {
        g_list->head = g_list->tail = g_list->cursor = e;
    } else {
        g_list->tail->next = e;
        e->prev = g_list->tail;
        g_list->tail = e;
    }
    g_list->count++;
}

int event_next(void) {
    if (!g_list || !g_list->cursor) return 0;
    if (g_list->cursor->next) {
        g_list->cursor = g_list->cursor->next;
        return 1;
    }
    return 0;
}

int event_prev(void) {
    if (!g_list || !g_list->cursor) return 0;
    if (g_list->cursor->prev) {
        g_list->cursor = g_list->cursor->prev;
        return 1;
    }
    return 0;
}

void event_display_current(void) {
    if (!g_list || !g_list->cursor) {
        printf("(no events)\n");
        return;
    }
    Event* e = g_list->cursor;
    char buf[32];
    strftime(buf, sizeof(buf), "%H:%M:%S", localtime(&e->timestamp));
    printf("[%d] %s | %s\n", e->id, buf, e->data);
}

void event_clear(void) {
    if (!g_list) return;
    Event* cur = g_list->head;
    while (cur) {
        Event* n = cur->next;
        free(cur);
        cur = n;
    }
    g_list->head = g_list->tail = g_list->cursor = NULL;
    g_list->count = 0;
}

void event_save_session(void) {
    FILE* f = fopen(SESSION_FILE, "w");
    if (!f) {
        printf("Warning: Could not save session to %s\n", SESSION_FILE);
        return;
    }
    fprintf(f, "%d %d\n", g_list->count, g_list->next_id);
    Event* cur = g_list->head;
    int cursor_pos = 0;
    int idx = 0;
    while (cur) {
        if (cur == g_list->cursor) cursor_pos = idx;
        fprintf(f, "%d|%ld|%s\n", cur->id, (long)cur->timestamp, cur->data);
        cur = cur->next;
        idx++;
    }
    fprintf(f, "CURSOR:%d\n", cursor_pos);
    fclose(f);
    printf("Session saved to %s\n", SESSION_FILE);
}

void event_load_session(void) {
    FILE* f = fopen(SESSION_FILE, "r");
    if (!f) return;
    int count, next_id;
    if (fscanf(f, "%d %d", &count, &next_id) != 2) {
        fclose(f);
        return;
    }
    event_clear();
    g_list->next_id = next_id;
    char line[MAX_EVENT_STR + 64];
    int cursor_pos = -1;
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "CURSOR:", 7) == 0) {
            sscanf(line + 7, "%d", &cursor_pos);
            break;
        }
        int id;
        long ts;
        char* sep = strchr(line, '|');
        if (!sep) continue;
        *sep = '\0';
        id = atoi(line);
        char* sep2 = strchr(sep + 1, '|');
        if (!sep2) continue;
        *sep2 = '\0';
        ts = atol(sep + 1);
        char* data = sep2 + 1;
        size_t len = strlen(data);
        if (len > 0 && data[len - 1] == '\n') data[len - 1] = '\0';
        Event* e = create_event(data);
        if (!e) continue;
        e->id = id;
        e->timestamp = (time_t)ts;
        if (!g_list->tail) {
            g_list->head = g_list->tail = e;
        } else {
            g_list->tail->next = e;
            e->prev = g_list->tail;
            g_list->tail = e;
        }
        g_list->count++;
    }
    Event* cur = g_list->head;
    for (int i = 0; i < cursor_pos && cur; i++) cur = cur->next;
    if (cur) g_list->cursor = cur;
    else g_list->cursor = g_list->head;
    fclose(f);
}

static void simulate_meter_events(void) {
    static int tick = 0;
    char buf[MAX_EVENT_STR];
    switch (tick % 4) {
        case 0: snprintf(buf, sizeof(buf), "Power: %d W", 1200 + (tick * 50) % 500); break;
        case 1: snprintf(buf, sizeof(buf), "Voltage: %d V", 220 + (tick % 5)); break;
        case 2: snprintf(buf, sizeof(buf), "Freq: 50.%02d Hz", tick % 20); break;
        default: snprintf(buf, sizeof(buf), "Status: OK"); break;
    }
    event_add(buf);
    tick++;
}

static int event_get_count(void) {
    return g_list ? g_list->count : 0;
}

void event_run(void) {
    if (event_get_count() == 0) {
        event_add("Power: 1150 W");
        event_add("Voltage: 220 V");
        event_add("Freq: 50.00 Hz");
    }
    event_display_current();

    while (g_running) {
        if (g_live_display) {
            simulate_meter_events();
            printf("\n[LIVE] New event logged. ");
            event_display_current();
        }
        printf("> ");
        int c = getchar();
        while (getchar() != '\n' && c != EOF);
        switch (c) {
            case 'n':
                if (event_next()) event_display_current();
                else printf("Already at newest event.\n");
                break;
            case 'p':
                if (event_prev()) event_display_current();
                else printf("Already at oldest event.\n");
                break;
            case 'r':
                g_live_display = 1;
                printf("Live display ON. New events will be shown.\n");
                break;
            case 'h':
                g_live_display = 0;
                printf("Live display PAUSED. Event collection continues.\n");
                break;
            case 'x':
                g_running = 0;
                event_save_session();
                printf("System terminated safely.\n");
                break;
            case 'c':
                event_clear();
                event_add("(buffer cleared - new session)");
                printf("All events cleared. Memory freed.\n");
                event_display_current();
                break;
            case EOF:
                g_running = 0;
                break;
            default:
                if (c != '\n') printf("Unknown command. Use n,p,r,h,x,c\n");
                break;
        }
    }
    event_clear();
    free(g_list);
    g_list = NULL;
}
