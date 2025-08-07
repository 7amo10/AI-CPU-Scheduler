/**
 * process.h
 * Header file for process management in the AI CPU Scheduler project
 * Contains function declarations for process control block (PCB) operations
 */

#ifndef PROCESS_H
#define PROCESS_H

#include "scheduler.h"

/* Function Declarations */

// Create a new process with the given parameters
PCB* process_create(int pid, const char* name, int priority, int burst_time, int arrival_time);

// Free the memory allocated for a process
void process_destroy(PCB* process);

// Update the state of a process
void process_update_state(PCB* process, ProcessState new_state, int current_time);

// Execute a process for the given time slice
// Returns the remaining time after execution
int process_execute(PCB* process, int time_slice, int current_time);

// Check if a process has completed execution
bool process_is_completed(PCB* process);

// Calculate and update waiting time, turnaround time, and response time
void process_update_metrics(PCB* process, int current_time);

// Print the details of a process (for debugging)
void process_print(PCB* process);

// Print the final metrics of a process (for evaluation)
void process_print_metrics(PCB* process);

// Generate a random process for simulation
PCB* process_generate_random(int pid, int max_burst_time, int max_priority, int current_time);

// Clone a process (create a copy)
PCB* process_clone(PCB* process);

// Compare two processes based on their PID
int process_compare_by_pid(PCB* p1, PCB* p2);

// Generate synthetic process characteristics for AI training
void process_generate_ai_features(PCB* process);

#endif /* PROCESS_H */