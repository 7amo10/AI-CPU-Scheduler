/**
 * process.c
 * Implementation of process management functions for the AI CPU Scheduler project
 */

#include "process.h"
#include <string.h>
#include <time.h>

/**
 * Create a new process with the given parameters
 * 
 * @param pid Process ID
 * @param name Process name
 * @param priority Process priority
 * @param burst_time Total CPU time needed
 * @param arrival_time Time when the process arrives
 * @return Pointer to the newly created process
 */
PCB* process_create(int pid, const char* name, int priority, int burst_time, int arrival_time) {
    PCB* process = (PCB*)malloc(sizeof(PCB));
    if (process == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for process\n");
        return NULL;
    }
    
    process->pid = pid;
    strncpy(process->name, name, MAX_PROCESS_NAME - 1);
    process->name[MAX_PROCESS_NAME - 1] = '\0';  // Ensure null termination
    
    process->priority = priority;
    process->burst_time = burst_time;
    process->remaining_time = burst_time;
    process->arrival_time = arrival_time;
    
    // Initialize other fields
    process->start_time = -1;  // Not started yet
    process->completion_time = -1;  // Not completed yet
    process->waiting_time = 0;
    process->turnaround_time = 0;
    process->response_time = -1;  // Not responded yet
    process->state = PROCESS_NEW;
    
    // Initialize AI features
    process->cpu_usage_pattern = 0.0f;
    process->memory_usage = 0.0f;
    process->io_frequency = 0.0f;
    
    return process;
}

/**
 * Free the memory allocated for a process
 * 
 * @param process Pointer to the process to destroy
 */
void process_destroy(PCB* process) {
    if (process != NULL) {
        free(process);
    }
}

/**
 * Update the state of a process
 * 
 * @param process Pointer to the process
 * @param new_state New state of the process
 * @param current_time Current simulation time
 */
void process_update_state(PCB* process, ProcessState new_state, int current_time) {
    if (process == NULL) return;
    
    ProcessState old_state = process->state;
    process->state = new_state;
    
    // Update metrics based on state transitions
    switch (new_state) {
        case PROCESS_RUNNING:
            if (old_state != PROCESS_RUNNING) {
                // First time running, update start time and response time
                if (process->start_time == -1) {
                    process->start_time = current_time;
                    process->response_time = current_time - process->arrival_time;
                }
            }
            break;
            
        case PROCESS_TERMINATED:
            // Process completed, update completion time and other metrics
            process->completion_time = current_time;
            process->turnaround_time = process->completion_time - process->arrival_time;
            process->waiting_time = process->turnaround_time - process->burst_time;
            break;
            
        default:
            break;
    }
}

/**
 * Execute a process for the given time slice
 * Returns the remaining time after execution
 * 
 * @param process Pointer to the process
 * @param time_slice Time slice for execution
 * @param current_time Current simulation time
 * @return Remaining time after execution
 */
int process_execute(PCB* process, int time_slice, int current_time) {
    if (process == NULL || process->state == PROCESS_TERMINATED) {
        return 0;
    }
    
    // Update state to running if not already
    if (process->state != PROCESS_RUNNING) {
        process_update_state(process, PROCESS_RUNNING, current_time);
    }
    
    // Execute for the time slice or until completion
    int execution_time = (process->remaining_time < time_slice) ? 
                          process->remaining_time : time_slice;
    
    process->remaining_time -= execution_time;
    
    // Check if process has completed
    if (process->remaining_time <= 0) {
        process_update_state(process, PROCESS_TERMINATED, current_time + execution_time);
        return 0;
    }
    
    return process->remaining_time;
}

/**
 * Check if a process has completed execution
 * 
 * @param process Pointer to the process
 * @return true if the process has completed, false otherwise
 */
bool process_is_completed(PCB* process) {
    if (process == NULL) return true;
    return process->state == PROCESS_TERMINATED || process->remaining_time <= 0;
}

/**
 * Calculate and update waiting time, turnaround time, and response time
 * 
 * @param process Pointer to the process
 * @param current_time Current simulation time
 */
void process_update_metrics(PCB* process, int current_time) {
    if (process == NULL) return;
    
    // Update metrics based on current state
    if (process->state == PROCESS_TERMINATED) {
        // Process already completed, metrics should be set
        if (process->completion_time == -1) {
            process->completion_time = current_time;
        }
    } else {
        // Process not completed yet, calculate metrics up to current time
        if (process->start_time == -1 && process->state == PROCESS_RUNNING) {
            // First time running
            process->start_time = current_time;
            process->response_time = current_time - process->arrival_time;
        }
        
        // Calculate waiting time up to current point
        int executed_time = process->burst_time - process->remaining_time;
        int elapsed_time = current_time - process->arrival_time;
        process->waiting_time = elapsed_time - executed_time;
    }
    
    // Calculate turnaround time
    if (process->state == PROCESS_TERMINATED) {
        process->turnaround_time = process->completion_time - process->arrival_time;
    } else {
        process->turnaround_time = current_time - process->arrival_time;
    }
}

/**
 * Print the details of a process (for debugging)
 * 
 * @param process Pointer to the process
 */
void process_print(PCB* process) {
    if (process == NULL) {
        printf("Process is NULL\n");
        return;
    }
    
    printf("Process Details:\n");
    printf("  PID: %d\n", process->pid);
    printf("  Name: %s\n", process->name);
    printf("  Priority: %d\n", process->priority);
    printf("  Burst Time: %d\n", process->burst_time);
    printf("  Remaining Time: %d\n", process->remaining_time);
    printf("  Arrival Time: %d\n", process->arrival_time);
    
    printf("  State: ");
    switch (process->state) {
        case PROCESS_NEW: printf("NEW\n"); break;
        case PROCESS_READY: printf("READY\n"); break;
        case PROCESS_RUNNING: printf("RUNNING\n"); break;
        case PROCESS_WAITING: printf("WAITING\n"); break;
        case PROCESS_TERMINATED: printf("TERMINATED\n"); break;
        default: printf("UNKNOWN\n"); break;
    }
    
    if (process->start_time != -1) {
        printf("  Start Time: %d\n", process->start_time);
    } else {
        printf("  Start Time: Not started yet\n");
    }
    
    if (process->completion_time != -1) {
        printf("  Completion Time: %d\n", process->completion_time);
    } else {
        printf("  Completion Time: Not completed yet\n");
    }
    
    printf("  Waiting Time: %d\n", process->waiting_time);
    printf("  Turnaround Time: %d\n", process->turnaround_time);
    
    if (process->response_time != -1) {
        printf("  Response Time: %d\n", process->response_time);
    } else {
        printf("  Response Time: Not responded yet\n");
    }
    
    // Print AI features
    printf("  CPU Usage Pattern: %.2f\n", process->cpu_usage_pattern);
    printf("  Memory Usage: %.2f MB\n", process->memory_usage);
    printf("  I/O Frequency: %.2f\n", process->io_frequency);
}

/**
 * Print the final metrics of a process (for evaluation)
 * 
 * @param process Pointer to the process
 */
void process_print_metrics(PCB* process) {
    if (process == NULL) {
        printf("Process is NULL\n");
        return;
    }
    
    printf("%-5d %-15s %-8d %-10d %-12d %-12d %-15d %-12d\n",
           process->pid, process->name, process->priority, process->burst_time,
           process->waiting_time, process->response_time, 
           process->turnaround_time, process->completion_time);
}

/**
 * Generate a random process for simulation
 * 
 * @param pid Process ID
 * @param max_burst_time Maximum burst time
 * @param max_priority Maximum priority
 * @param current_time Current simulation time (used as arrival time)
 * @return Pointer to the newly created random process
 */
PCB* process_generate_random(int pid, int max_burst_time, int max_priority, int current_time) {
    // Generate random values
    int burst_time = rand() % max_burst_time + 1;  // 1 to max_burst_time
    int priority = rand() % max_priority + 1;      // 1 to max_priority
    
    // Generate a random name
    char name[MAX_PROCESS_NAME];
    snprintf(name, MAX_PROCESS_NAME, "P%d", pid);
    
    // Create the process
    PCB* process = process_create(pid, name, priority, burst_time, current_time);
    
    // Generate AI features
    process_generate_ai_features(process);
    
    return process;
}

/**
 * Clone a process (create a copy)
 * 
 * @param process Pointer to the process to clone
 * @return Pointer to the cloned process
 */
PCB* process_clone(PCB* process) {
    if (process == NULL) return NULL;
    
    PCB* clone = (PCB*)malloc(sizeof(PCB));
    if (clone == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for process clone\n");
        return NULL;
    }
    
    // Copy all fields
    memcpy(clone, process, sizeof(PCB));
    
    return clone;
}

/**
 * Compare two processes based on their PID
 * 
 * @param p1 Pointer to the first process
 * @param p2 Pointer to the second process
 * @return Negative if p1 < p2, 0 if p1 == p2, positive if p1 > p2
 */
int process_compare_by_pid(PCB* p1, PCB* p2) {
    if (p1 == NULL && p2 == NULL) return 0;
    if (p1 == NULL) return -1;
    if (p2 == NULL) return 1;
    
    return p1->pid - p2->pid;
}

/**
 * Generate synthetic process characteristics for AI training
 * 
 * @param process Pointer to the process
 */
void process_generate_ai_features(PCB* process) {
    if (process == NULL) return;
    
    // Generate random AI features for simulation
    // In a real system, these would be measured from actual process behavior
    
    // CPU usage pattern (0.0 to 1.0)
    // Higher values indicate CPU-bound processes
    process->cpu_usage_pattern = (float)rand() / RAND_MAX;
    
    // Memory usage (0 to 1000 MB)
    process->memory_usage = ((float)rand() / RAND_MAX) * 1000.0f;
    
    // I/O frequency (0.0 to 1.0)
    // Higher values indicate I/O-bound processes
    process->io_frequency = (float)rand() / RAND_MAX;
}