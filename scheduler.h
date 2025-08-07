/**
 * scheduler.h
 * Header file for the AI CPU Scheduler project
 * Contains data structures and function declarations for the scheduler
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* Constants */
#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 50

/* Process States */
typedef enum {
    PROCESS_NEW,
    PROCESS_READY,
    PROCESS_RUNNING,
    PROCESS_WAITING,
    PROCESS_TERMINATED
} ProcessState;

/* Process Control Block (PCB) */
typedef struct {
    int pid;                    // Process ID
    char name[MAX_PROCESS_NAME]; // Process name
    int priority;               // Process priority (lower value means higher priority)
    int burst_time;             // Total CPU time needed
    int remaining_time;         // Remaining CPU time needed
    int arrival_time;           // Time when the process arrives
    int start_time;             // Time when the process first gets CPU
    int completion_time;        // Time when the process completes
    int waiting_time;           // Total time spent waiting
    int turnaround_time;        // Completion time - Arrival time
    int response_time;          // Start time - Arrival time
    ProcessState state;         // Current state of the process
    
    // Additional metrics for AI features
    float cpu_usage_pattern;    // CPU usage pattern (0-1)
    float memory_usage;         // Memory usage (in MB)
    float io_frequency;         // I/O operations frequency
} PCB;

/* Scheduler Types */
typedef enum {
    SCHEDULER_FCFS,             // First Come First Serve
    SCHEDULER_SJF,              // Shortest Job First (non-preemptive)
    SCHEDULER_SRTF,             // Shortest Remaining Time First (preemptive)
    SCHEDULER_RR,               // Round Robin
    SCHEDULER_PRIORITY,         // Priority Scheduling (non-preemptive)
    SCHEDULER_PRIORITY_PREEMPTIVE, // Priority Scheduling (preemptive)
    SCHEDULER_AI                // AI-based Scheduler
} SchedulerType;

/* Scheduler Context */
typedef struct {
    SchedulerType type;         // Type of scheduler
    int time_quantum;           // Time quantum for Round Robin
    int current_time;           // Current simulation time
    PCB* running_process;       // Currently running process
    bool is_preemptive;         // Whether scheduler is preemptive
} SchedulerContext;

/* Function Declarations */

// Scheduler initialization
void scheduler_init(SchedulerContext* context, SchedulerType type, int time_quantum);

// Schedule next process based on the scheduling algorithm
PCB* schedule_next_process(SchedulerContext* context, PCB* ready_queue, int queue_size);

// FCFS (First Come First Serve) scheduling algorithm
PCB* fcfs_schedule(PCB* ready_queue, int queue_size);

// SJF (Shortest Job First) scheduling algorithm
PCB* sjf_schedule(PCB* ready_queue, int queue_size);

// SRTF (Shortest Remaining Time First) scheduling algorithm
PCB* srtf_schedule(PCB* ready_queue, int queue_size);

// Round Robin scheduling algorithm
PCB* round_robin_schedule(PCB* ready_queue, int queue_size, int time_quantum, int current_time);

// Priority scheduling algorithm
PCB* priority_schedule(PCB* ready_queue, int queue_size, bool preemptive);

// AI-based scheduling algorithm (to be implemented in Phase 3)
PCB* ai_schedule(PCB* ready_queue, int queue_size, int current_time);

// Update process state after scheduling decision
void update_process_state(PCB* process, ProcessState new_state, int current_time);

// Calculate and update process metrics
void update_process_metrics(PCB* process, int current_time);

#endif /* SCHEDULER_H */