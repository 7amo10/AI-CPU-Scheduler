/**
 * queue.h
 * Header file for queue management in the AI CPU Scheduler project
 * Contains data structures and function declarations for process queues
 */

#ifndef QUEUE_H
#define QUEUE_H

#include "scheduler.h"

/* Process Queue Structure */
typedef struct {
    PCB* processes[MAX_PROCESSES];  // Array of process pointers
    int front;                      // Index of the front element
    int rear;                       // Index of the rear element
    int size;                       // Current number of elements in the queue
    int capacity;                   // Maximum capacity of the queue
} ProcessQueue;

/* Function Declarations */

// Initialize an empty process queue
void queue_init(ProcessQueue* queue, int capacity);

// Check if the queue is empty
bool queue_is_empty(ProcessQueue* queue);

// Check if the queue is full
bool queue_is_full(ProcessQueue* queue);

// Get the current size of the queue
int queue_size(ProcessQueue* queue);

// Add a process to the rear of the queue
bool queue_enqueue(ProcessQueue* queue, PCB* process);

// Remove and return the process at the front of the queue
PCB* queue_dequeue(ProcessQueue* queue);

// Peek at the process at the front of the queue without removing it
PCB* queue_peek(ProcessQueue* queue);

// Find a process in the queue by PID
PCB* queue_find_by_pid(ProcessQueue* queue, int pid);

// Remove a specific process from the queue by PID
PCB* queue_remove_by_pid(ProcessQueue* queue, int pid);

// Sort the queue based on a specific criterion (for priority, SJF, etc.)
void queue_sort(ProcessQueue* queue, int (*compare)(PCB*, PCB*));

// Print the contents of the queue (for debugging)
void queue_print(ProcessQueue* queue);

// Clear the queue (remove all processes)
void queue_clear(ProcessQueue* queue);

// Comparison functions for sorting
int compare_by_arrival_time(PCB* p1, PCB* p2);
int compare_by_burst_time(PCB* p1, PCB* p2);
int compare_by_remaining_time(PCB* p1, PCB* p2);
int compare_by_priority(PCB* p1, PCB* p2);

#endif /* QUEUE_H */