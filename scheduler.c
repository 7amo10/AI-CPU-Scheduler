/**
 * scheduler.c
 * Implementation of scheduler functions for the AI CPU Scheduler project
 */

#include "scheduler.h"
#include "process.h"
#include <string.h>

/**
 * Initialize the scheduler context
 * 
 * @param context Pointer to the scheduler context
 * @param type Type of scheduler
 * @param time_quantum Time quantum for Round Robin
 */
void scheduler_init(SchedulerContext* context, SchedulerType type, int time_quantum) {
    if (context == NULL) return;
    
    context->type = type;
    context->time_quantum = time_quantum;
    context->current_time = 0;
    context->running_process = NULL;
    
    // Set preemptive flag based on scheduler type
    switch (type) {
        case SCHEDULER_SRTF:
        case SCHEDULER_PRIORITY_PREEMPTIVE:
        case SCHEDULER_RR:
            context->is_preemptive = true;
            break;
        default:
            context->is_preemptive = false;
            break;
    }
}

/**
 * Schedule next process based on the scheduling algorithm
 * 
 * @param context Pointer to the scheduler context
 * @param ready_queue Array of ready processes
 * @param queue_size Size of the ready queue
 * @return Pointer to the next process to run
 */
PCB* schedule_next_process(SchedulerContext* context, PCB* ready_queue, int queue_size) {
    if (context == NULL || ready_queue == NULL || queue_size <= 0) {
        return NULL;
    }
    
    // Select scheduling algorithm based on context type
    switch (context->type) {
        case SCHEDULER_FCFS:
            return fcfs_schedule(ready_queue, queue_size);
            
        case SCHEDULER_SJF:
            return sjf_schedule(ready_queue, queue_size);
            
        case SCHEDULER_SRTF:
            return srtf_schedule(ready_queue, queue_size);
            
        case SCHEDULER_RR:
            return round_robin_schedule(ready_queue, queue_size, 
                                       context->time_quantum, context->current_time);
            
        case SCHEDULER_PRIORITY:
            return priority_schedule(ready_queue, queue_size, false);
            
        case SCHEDULER_PRIORITY_PREEMPTIVE:
            return priority_schedule(ready_queue, queue_size, true);
            
        case SCHEDULER_AI:
            return ai_schedule(ready_queue, queue_size, context->current_time);
            
        default:
            // Default to FCFS if unknown scheduler type
            return fcfs_schedule(ready_queue, queue_size);
    }
}

/**
 * FCFS (First Come First Serve) scheduling algorithm
 * Selects the process that arrived first
 * 
 * @param ready_queue Array of ready processes
 * @param queue_size Size of the ready queue
 * @return Pointer to the next process to run
 */
PCB* fcfs_schedule(PCB* ready_queue, int queue_size) {
    if (ready_queue == NULL || queue_size <= 0) {
        return NULL;
    }
    
    // Find the process with the earliest arrival time
    PCB* selected_process = &ready_queue[0];
    int earliest_arrival = ready_queue[0].arrival_time;
    
    for (int i = 1; i < queue_size; i++) {
        if (ready_queue[i].arrival_time < earliest_arrival) {
            earliest_arrival = ready_queue[i].arrival_time;
            selected_process = &ready_queue[i];
        }
    }
    
    return selected_process;
}

/**
 * SJF (Shortest Job First) scheduling algorithm
 * Selects the process with the shortest burst time
 * 
 * @param ready_queue Array of ready processes
 * @param queue_size Size of the ready queue
 * @return Pointer to the next process to run
 */
PCB* sjf_schedule(PCB* ready_queue, int queue_size) {
    if (ready_queue == NULL || queue_size <= 0) {
        return NULL;
    }
    
    // Find the process with the shortest burst time
    PCB* selected_process = &ready_queue[0];
    int shortest_burst = ready_queue[0].burst_time;
    
    for (int i = 1; i < queue_size; i++) {
        if (ready_queue[i].burst_time < shortest_burst) {
            shortest_burst = ready_queue[i].burst_time;
            selected_process = &ready_queue[i];
        }
    }
    
    return selected_process;
}

/**
 * SRTF (Shortest Remaining Time First) scheduling algorithm
 * Selects the process with the shortest remaining time
 * 
 * @param ready_queue Array of ready processes
 * @param queue_size Size of the ready queue
 * @return Pointer to the next process to run
 */
PCB* srtf_schedule(PCB* ready_queue, int queue_size) {
    if (ready_queue == NULL || queue_size <= 0) {
        return NULL;
    }
    
    // Find the process with the shortest remaining time
    PCB* selected_process = &ready_queue[0];
    int shortest_remaining = ready_queue[0].remaining_time;
    
    for (int i = 1; i < queue_size; i++) {
        if (ready_queue[i].remaining_time < shortest_remaining) {
            shortest_remaining = ready_queue[i].remaining_time;
            selected_process = &ready_queue[i];
        }
    }
    
    return selected_process;
}

/**
 * Round Robin scheduling algorithm
 * Selects processes in a circular manner, giving each a fixed time slice
 * 
 * @param ready_queue Array of ready processes
 * @param queue_size Size of the ready queue
 * @param time_quantum Time quantum for each process
 * @param current_time Current simulation time
 * @return Pointer to the next process to run
 */
PCB* round_robin_schedule(PCB* ready_queue, int queue_size, int time_quantum, int current_time) {
    if (ready_queue == NULL || queue_size <= 0 || time_quantum <= 0) {
        return NULL;
    }
    
    // In Round Robin, we select the next process in the queue
    // This is a simplified implementation; a real RR would keep track of the last selected process
    
    // For this implementation, we'll select based on arrival time and a modulo of current time
    // This simulates a circular queue behavior
    
    // Sort processes by arrival time (we assume they're already sorted)
    // Then select based on position in queue and current time
    
    int index = (current_time / time_quantum) % queue_size;
    return &ready_queue[index];
}

/**
 * Priority scheduling algorithm
 * Selects the process with the highest priority (lowest priority number)
 * 
 * @param ready_queue Array of ready processes
 * @param queue_size Size of the ready queue
 * @param preemptive Whether to use preemptive priority scheduling
 * @return Pointer to the next process to run
 */
PCB* priority_schedule(PCB* ready_queue, int queue_size, bool preemptive) {
    if (ready_queue == NULL || queue_size <= 0) {
        return NULL;
    }
    
    // Find the process with the highest priority (lowest priority number)
    PCB* selected_process = &ready_queue[0];
    int highest_priority = ready_queue[0].priority;
    
    for (int i = 1; i < queue_size; i++) {
        if (ready_queue[i].priority < highest_priority) {
            highest_priority = ready_queue[i].priority;
            selected_process = &ready_queue[i];
        }
    }
    
    return selected_process;
}

/**
 * AI-based scheduling algorithm (placeholder for Phase 3)
 * This will be implemented in Phase 3 with the AI model integration
 * 
 * @param ready_queue Array of ready processes
 * @param queue_size Size of the ready queue
 * @param current_time Current simulation time
 * @return Pointer to the next process to run
 */
PCB* ai_schedule(PCB* ready_queue, int queue_size, int current_time) {
    if (ready_queue == NULL || queue_size <= 0) {
        return NULL;
    }
    
    // Placeholder: For now, just use FCFS as a fallback
    // This will be replaced with AI-based decision making in Phase 3
    return fcfs_schedule(ready_queue, queue_size);
}

/**
 * Update process state after scheduling decision
 * 
 * @param process Pointer to the process
 * @param new_state New state of the process
 * @param current_time Current simulation time
 */
void update_process_state(PCB* process, ProcessState new_state, int current_time) {
    if (process == NULL) return;
    
    // Use the process_update_state function from process.c
    process_update_state(process, new_state, current_time);
}

/**
 * Calculate and update process metrics
 * 
 * @param process Pointer to the process
 * @param current_time Current simulation time
 */
void update_process_metrics(PCB* process, int current_time) {
    if (process == NULL) return;
    
    // Use the process_update_metrics function from process.c
    process_update_metrics(process, current_time);
}