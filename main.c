#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"

#define MAX_LINE_LEN 256
#define MAX_SERVED 4096
#define MAX_CONSECUTIVE_PRIORITY 3

static void trim_line_end(char *line) {
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[--len] = '\0';
    }
}

static bool serve_next_client(t_queue *priority_q,
                              t_queue *general_q,
                              int *consecutive_priority,
                              t_client *served_out) {
    bool has_priority = !queue_is_empty(priority_q);
    bool has_general = !queue_is_empty(general_q);

    if (!has_priority && !has_general) {
        return false;
    }

    if (has_priority && (*consecutive_priority < MAX_CONSECUTIVE_PRIORITY || !has_general)) {
        if (queue_dequeue(priority_q, served_out)) {
            (*consecutive_priority)++;
            return true;
        }
        return false;
    }

    if (has_general && queue_dequeue(general_q, served_out)) {
        *consecutive_priority = 0;
        return true;
    }

    return false;
}

static void print_served_list(const t_client served[], size_t count) {
    for (size_t i = 0; i < count; i++) {
        printf("%s\n", served[i].name);
    }
}

int main(void) {
    t_queue priority_queue;
    t_queue general_queue;
    t_client served[MAX_SERVED];
    size_t served_count = 0;
    int consecutive_priority = 0;
    char line[MAX_LINE_LEN];

    queue_init(&priority_queue);
    queue_init(&general_queue);

    while (fgets(line, sizeof(line), stdin) != NULL) {
        trim_line_end(line);

        if (line[0] == '\0') {
            continue;
        }

        if (strcmp(line, "f") == 0) {
            break;
        }

        if (strcmp(line, "s") == 0) {
            t_client next;
            if (served_count < MAX_SERVED &&
                serve_next_client(&priority_queue, &general_queue,
                                  &consecutive_priority, &next)) {
                served[served_count++] = next;
            }
            continue;
        }

        if ((strncmp(line, "p ", 2) == 0 || strncmp(line, "g ", 2) == 0) &&
            line[2] != '\0') {
            t_client client;
            snprintf(client.name, sizeof(client.name), "%s", line + 2);

            if (line[0] == 'p') {
                queue_enqueue(&priority_queue, client);
            } else {
                queue_enqueue(&general_queue, client);
            }
        }
    }

    print_served_list(served, served_count);
    return 0;
}
