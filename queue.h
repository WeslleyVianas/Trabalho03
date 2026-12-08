#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>
#include <stddef.h>

#define QUEUE_CAPACITY 1024
#define MAX_NAME_LEN 128

typedef struct {
    char name[MAX_NAME_LEN];
} t_client;

typedef struct {
    t_client items[QUEUE_CAPACITY];
    size_t front;
    size_t rear;
    size_t size;
} t_queue;

void queue_init(t_queue *q);
bool queue_is_empty(const t_queue *q);
bool queue_is_full(const t_queue *q);
bool queue_enqueue(t_queue *q, t_client client);
bool queue_dequeue(t_queue *q, t_client *out_client);

#endif
