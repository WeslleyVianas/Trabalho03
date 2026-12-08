#include "queue.h"

#include <string.h>

void queue_init(t_queue *q) {
    if (q == NULL) {
        return;
    }
    q->front = 0;
    q->rear = 0;
    q->size = 0;
}

bool queue_is_empty(const t_queue *q) {
    return q == NULL || q->size == 0;
}

bool queue_is_full(const t_queue *q) {
    return q != NULL && q->size == QUEUE_CAPACITY;
}

bool queue_enqueue(t_queue *q, t_client client) {
    if (q == NULL || queue_is_full(q)) {
        return false;
    }
    q->items[q->rear] = client;
    q->rear = (q->rear + 1) % QUEUE_CAPACITY;
    q->size++;
    return true;
}

bool queue_dequeue(t_queue *q, t_client *out_client) {
    if (q == NULL || queue_is_empty(q)) {
        return false;
    }
    if (out_client != NULL) {
        *out_client = q->items[q->front];
    }
    q->front = (q->front + 1) % QUEUE_CAPACITY;
    q->size--;
    return true;
}
