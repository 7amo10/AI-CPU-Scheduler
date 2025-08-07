/**
 * queue.c
 * Implementation of queue management functions for the AI CPU Scheduler project
 */

#include "queue.h"
#include <string.h>

/**
 * Initialize an empty process queue
 * 
 * @param queue Pointer to the queue to initialize
 * @param capacity Maximum capacity of the queue
 */
void queue_init(ProcessQueue* queue, int capacity) {
    if (queue == NULL) return;
    
    queue->front = 0;
    queue->rear = -1;
    queue->size = 0;
    queue->capacity = (capacity > 0 && capacity <= MAX_PROCESSES) ? capacity : MAX_PROCESSES;
    
    // Initialize all process pointers to NULL
    for (int i = 0; i < MAX_PROCESSES; i++) {
        queue->processes[i] = NULL;
    }
}

/**
 * Check if the queue is empty
 * 
 * @param queue Pointer to the queue to check
 * @return true if the queue is empty, false otherwise
 */
bool queue_is_empty(ProcessQueue* queue) {
    if (queue == NULL) return true;
    return queue->size == 0;
}

/**
 * Check if the queue is full
 * 
 * @param queue Pointer to the queue to check
 * @return true if the queue is full, false otherwise
 */
bool queue_is_full(ProcessQueue* queue) {
    if (queue == NULL) return true;
    return queue->size >= queue->capacity;
}

/**
 * Get the current size of the queue
 * 
 * @param queue Pointer to the queue
 * @return Current number of elements in the queue
 */
int queue_size(ProcessQueue* queue) {
    if (queue == NULL) return 0;
    return queue->size;
}

/**
 * Add a process to the rear of the queue
 * 
 * @param queue Pointer to the queue
 * @param process Pointer to the process to add
 * @return true if the process was added successfully, false otherwise
 */
bool queue_enqueue(ProcessQueue* queue, PCB* process) {
    if (queue == NULL || process == NULL || queue_is_full(queue)) {
        return false;
    }
    
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->processes[queue->rear] = process;
    queue->size++;
    
    return true;
}

/**
 * Remove and return the process at the front of the queue
 * 
 * @param queue Pointer to the queue
 * @return Pointer to the removed process, or NULL if the queue is empty
 */
PCB* queue_dequeue(ProcessQueue* queue) {
    if (queue == NULL || queue_is_empty(queue)) {
        return NULL;
    }
    
    PCB* process = queue->processes[queue->front];
    queue->processes[queue->front] = NULL;
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    
    return process;
}

/**
 * Peek at the process at the front of the queue without removing it
 * 
 * @param queue Pointer to the queue
 * @return Pointer to the process at the front, or NULL if the queue is empty
 */
PCB* queue_peek(ProcessQueue* queue) {
    if (queue == NULL || queue_is_empty(queue)) {
        return NULL;
    }
    
    return queue->processes[queue->front];
}

/**
 * Find a process in the queue by PID
 * 
 * @param queue Pointer to the queue
 * @param pid Process ID to find
 * @return Pointer to the found process, or NULL if not found
 */
PCB* queue_find_by_pid(ProcessQueue* queue, int pid) {
    if (queue == NULL || queue_is_empty(queue)) {
        return NULL;
    }
    
    int index = queue->front;
    for (int i = 0; i < queue->size; i++) {
        if (queue->processes[index]->pid == pid) {
            return queue->processes[index];
        }
        index = (index + 1) % queue->capacity;
    }
    
    return NULL;
}

/**
 * Remove a specific process from the queue by PID
 * 
 * @param queue Pointer to the queue
 * @param pid Process ID to remove
 * @return Pointer to the removed process, or NULL if not found
 */
PCB* queue_remove_by_pid(ProcessQueue* queue, int pid) {
    if (queue == NULL || queue_is_empty(queue)) {
        return NULL;
    }
    
    // Find the process index
    int index = queue->front;
    int found_index = -1;
    
    for (int i = 0; i < queue->size; i++) {
        if (queue->processes[index]->pid == pid) {
            found_index = index;
            break;
        }
        index = (index + 1) % queue->capacity;
    }
    
    // If process not found, return NULL
    if (found_index == -1) {
        return NULL;
    }
    
    // Save the process to return
    PCB* process = queue->processes[found_index];
    
    // Shift elements to fill the gap
    index = found_index;
    int next_index;
    
    for (int i = 0; i < queue->size - 1; i++) {
        next_index = (index + 1) % queue->capacity;
        queue->processes[index] = queue->processes[next_index];
        index = next_index;
        
        // Stop when we reach the rear
        if (index == queue->rear) {
            break;
        }
    }
    
    // Update rear and size
    queue->rear = (queue->rear - 1 + queue->capacity) % queue->capacity;
    queue->size--;
    
    return process;
}

/**
 * Sort the queue based on a specific criterion
 * 
 * @param queue Pointer to the queue
 * @param compare Comparison function for sorting
 */
void queue_sort(ProcessQueue* queue, int (*compare)(PCB*, PCB*)) {
    if (queue == NULL || queue_is_empty(queue) || compare == NULL) {
        return;
    }
    
    // Copy processes to a temporary array for sorting
    PCB* temp[MAX_PROCESSES];
    int count = 0;
    int index = queue->front;
    
    for (int i = 0; i < queue->size; i++) {
        temp[count++] = queue->processes[index];
        index = (index + 1) % queue->capacity;
    }
    
    // Simple bubble sort (can be replaced with a more efficient algorithm)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (compare(temp[j], temp[j + 1]) > 0) {
                PCB* swap = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = swap;
            }
        }
    }
    
    // Reset queue and add sorted processes back
    queue->front = 0;
    queue->rear = count - 1;
    
    for (int i = 0; i < count; i++) {
        queue->processes[i] = temp[i];
    }
}

/**
 * Print the contents of the queue (for debugging)
 * 
 * @param queue Pointer to the queue
 */
void queue_print(ProcessQueue* queue) {
    if (queue == NULL) {
        printf("Queue is NULL\n");
        return;
    }
    
    if (queue_is_empty(queue)) {
        printf("Queue is empty\n");
        return;
    }
    
    printf("Queue (size: %d):\n", queue->size);
    int index = queue->front;
    
    for (int i = 0; i < queue->size; i++) {
        PCB* process = queue->processes[index];
        printf("  [%d] PID: %d, Name: %s, Priority: %d, Burst Time: %d, Remaining Time: %d\n",
               i, process->pid, process->name, process->priority, 
               process->burst_time, process->remaining_time);
        
        index = (index + 1) % queue->capacity;
    }
}

/**
 * Clear the queue (remove all processes)
 * 
 * @param queue Pointer to the queue
 */
void queue_clear(ProcessQueue* queue) {
    if (queue == NULL) return;
    
    queue->front = 0;
    queue->rear = -1;
    queue->size = 0;
    
    // Set all process pointers to NULL
    for (int i = 0; i < queue->capacity; i++) {
        queue->processes[i] = NULL;
    }
}

/**
 * Comparison function for sorting by arrival time
 */
int compare_by_arrival_time(PCB* p1, PCB* p2) {
    if (p1 == NULL && p2 == NULL) return 0;
    if (p1 == NULL) return 1;
    if (p2 == NULL) return -1;
    
    return p1->arrival_time - p2->arrival_time;
}

/**
 * Comparison function for sorting by burst time
 */
int compare_by_burst_time(PCB* p1, PCB* p2) {
    if (p1 == NULL && p2 == NULL) return 0;
    if (p1 == NULL) return 1;
    if (p2 == NULL) return -1;
    
    return p1->burst_time - p2->burst_time;
}

/**
 * Comparison function for sorting by remaining time
 */
int compare_by_remaining_time(PCB* p1, PCB* p2) {
    if (p1 == NULL && p2 == NULL) return 0;
    if (p1 == NULL) return 1;
    if (p2 == NULL) return -1;
    
    return p1->remaining_time - p2->remaining_time;
}

/**
 * Comparison function for sorting by priority
 */
int compare_by_priority(PCB* p1, PCB* p2) {
    if (p1 == NULL && p2 == NULL) return 0;
    if (p1 == NULL) return 1;
    if (p2 == NULL) return -1;
    
    return p1->priority - p2->priority;
}