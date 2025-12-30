#include "ringbuffer.h"
#include <pthread.h>

#define MAX_CAPACITY 1024

static int buffer[MAX_CAPACITY];
static int max_size = 0;
static int head = 0;
static int tail = 0;
static int count = 0;
static pthread_mutex_t lock;

void ringbuffer_init(int size) {
    if (size > MAX_CAPACITY) {
        max_size = MAX_CAPACITY;
    } else {
        max_size = size;
    }

    head = 0;
    tail = 0;
    count = 0;
    pthread_mutex_init(&lock, NULL);
}

int ringbuffer_add(int value) {
    int status = -1;
    pthread_mutex_lock(&lock);

    if (count < max_size) {
        buffer[head] = value;
        head = (head + 1) % max_size;
        count++;
        status = 0;
    }

    pthread_mutex_unlock(&lock);
    return status;
}

int ringbuffer_remove(int* value) {
    int status = -1;
    pthread_mutex_lock(&lock);

    if (count > 0) {
        *value = buffer[tail];
        tail = (tail + 1) % max_size;
        count--;
        status = 0;
    }

    pthread_mutex_unlock(&lock);
    return status;
}

int ringbuffer_is_full() {
    pthread_mutex_lock(&lock);
    int full = (count == max_size) ? 1 : 0;
    pthread_mutex_unlock(&lock);
    return full;
}

int ringbuffer_is_empty() {
    pthread_mutex_lock(&lock);
    int empty = (count == 0) ? 1 : 0;
    pthread_mutex_unlock(&lock);
    return empty;
}

int ringbuffer_size() {
    pthread_mutex_lock(&lock);
    int s = count;
    pthread_mutex_unlock(&lock);
    return s;
}
