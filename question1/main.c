#include "event_log.h"
#include <stdio.h>

int main(void) {
    event_list_init();
    event_load_session();

    printf("Smart Energy Meter Gateway - Event History\n");
    printf("Commands: n=next, p=prev, r=live, h=halt live, x=exit, c=clear\n");
    printf("Buffer: max %d events. Cursor starts at oldest.\n\n", MAX_EVENTS);

    event_run();
    return 0;
}
