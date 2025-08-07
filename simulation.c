/**
 * simulation.c
 * Implementation of simulation environment functions for the AI CPU Scheduler project
 */

#include "simulation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/**
 * Initialize simulation configuration with default values
 * 
 * @param config Pointer to the simulation configuration
 */
void simulation_config_init(SimulationConfig* config) {
    if (config == NULL) return;
    
    config->num_processes = 10;
    config->max_burst_time = 20;
    config->max_priority = 10;
    config->time_quantum = 2;
    config->simulation_duration = 100;
    config->random_seed = true;
    config->seed = time(NULL);
    config->scheduler_type = SCHEDULER_FCFS;
}

/**
 * Initialize simulation state
 * 
 * @param state Pointer to the simulation state
 * @param config Pointer to the simulation configuration
 */
void simulation_init(SimulationState* state, SimulationConfig* config) {
    if (state == NULL || config == NULL) return;
    
    // Initialize random seed
    if (config->random_seed) {
        srand(config->seed);
    } else {
        srand(config->seed);
    }
    
    // Allocate memory for processes
    state->processes = (PCB*)malloc(config->num_processes * sizeof(PCB));
    if (state->processes == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for processes\n");
        exit(EXIT_FAILURE);
    }
    
    // Initialize queues
    queue_init(&state->ready_queue, config->num_processes);
    queue_init(&state->waiting_queue, config->num_processes);
    queue_init(&state->finished_queue, config->num_processes);
    
    // Initialize scheduler
    scheduler_init(&state->scheduler, config->scheduler_type, config->time_quantum);
    
    // Initialize metrics
    metrics_init(&state->metrics);
    
    // Initialize other state variables
    state->current_time = 0;
    state->next_pid = 1;
    state->simulation_complete = false;
}

/**
 * Generate processes for simulation
 * 
 * @param state Pointer to the simulation state
 * @param config Pointer to the simulation configuration
 */
void simulation_generate_processes(SimulationState* state, SimulationConfig* config) {
    if (state == NULL || config == NULL) return;
    
    for (int i = 0; i < config->num_processes; i++) {
        // Generate random arrival time (0 to simulation_duration/2)
        int arrival_time = rand() % (config->simulation_duration / 2);
        
        // Create a random process
        PCB* process = process_generate_random(
            state->next_pid++,
            config->max_burst_time,
            config->max_priority,
            arrival_time
        );
        
        // Copy process to the processes array
        memcpy(&state->processes[i], process, sizeof(PCB));
        
        // Free the temporary process
        free(process);
    }
    
    // Sort processes by arrival time
    for (int i = 0; i < config->num_processes - 1; i++) {
        for (int j = 0; j < config->num_processes - i - 1; j++) {
            if (state->processes[j].arrival_time > state->processes[j + 1].arrival_time) {
                PCB temp = state->processes[j];
                state->processes[j] = state->processes[j + 1];
                state->processes[j + 1] = temp;
            }
        }
    }
}

/**
 * Run the simulation
 * 
 * @param state Pointer to the simulation state
 * @param config Pointer to the simulation configuration
 */
void simulation_run(SimulationState* state, SimulationConfig* config) {
    if (state == NULL || config == NULL) return;
    
    printf("Starting simulation with %s scheduler...\n", 
           config->scheduler_type == SCHEDULER_FCFS ? "FCFS" :
           config->scheduler_type == SCHEDULER_SJF ? "SJF" :
           config->scheduler_type == SCHEDULER_SRTF ? "SRTF" :
           config->scheduler_type == SCHEDULER_RR ? "Round Robin" :
           config->scheduler_type == SCHEDULER_PRIORITY ? "Priority" :
           config->scheduler_type == SCHEDULER_PRIORITY_PREEMPTIVE ? "Preemptive Priority" :
           config->scheduler_type == SCHEDULER_AI ? "AI-based" : "Unknown");
    
    // Run simulation until completion
    while (!simulation_is_complete(state, config)) {
        simulation_step(state, config);
    }
    
    // Calculate final metrics
    metrics_calculate(&state->metrics, state->processes, config->num_processes, state->current_time);
    
    printf("Simulation completed at time %d\n", state->current_time);
}

/**
 * Run a single time step of the simulation
 * 
 * @param state Pointer to the simulation state
 * @param config Pointer to the simulation configuration
 * @return true if simulation should continue, false if complete
 */
bool simulation_step(SimulationState* state, SimulationConfig* config) {
    if (state == NULL || config == NULL) return false;
    
    // Check if simulation is already complete
    if (state->simulation_complete) {
        return false;
    }
    
    // Check for new arrivals at current time
    for (int i = 0; i < config->num_processes; i++) {
        if (state->processes[i].arrival_time == state->current_time) {
            // Process arrives, add to ready queue
            state->processes[i].state = PROCESS_READY;
            queue_enqueue(&state->ready_queue, &state->processes[i]);
            printf("Time %d: Process %d arrived\n", state->current_time, state->processes[i].pid);
        }
    }
    
    // Check if there's a running process
    PCB* running_process = state->scheduler.running_process;
    
    if (running_process == NULL) {
        // No process running, select one from ready queue
        if (!queue_is_empty(&state->ready_queue)) {
            // Select next process based on scheduling algorithm
            running_process = schedule_next_process(
                &state->scheduler,
                state->ready_queue.processes[0],
                state->ready_queue.size
            );
            
            // Remove the selected process from ready queue
            queue_remove_by_pid(&state->ready_queue, running_process->pid);
            
            // Set as running process
            state->scheduler.running_process = running_process;
            
            // Update process state
            update_process_state(running_process, PROCESS_RUNNING, state->current_time);
            
            printf("Time %d: Process %d started running\n", 
                   state->current_time, running_process->pid);
            
            // Increment context switches
            state->metrics.context_switches++;
        }
    }
    
    // Execute the running process for one time unit
    if (running_process != NULL) {
        int remaining_time = process_execute(running_process, 1, state->current_time);
        
        if (remaining_time <= 0) {
            // Process completed
            printf("Time %d: Process %d completed\n", 
                   state->current_time, running_process->pid);
            
            // Add to finished queue
            queue_enqueue(&state->finished_queue, running_process);
            
            // Update metrics
            metrics_update_with_process(&state->metrics, running_process);
            
            // Clear running process
            state->scheduler.running_process = NULL;
        } else if (config->scheduler_type == SCHEDULER_RR && 
                  (state->current_time % config->time_quantum == 0) && 
                  state->current_time > 0) {
            // Time quantum expired for Round Robin
            printf("Time %d: Process %d time quantum expired\n", 
                   state->current_time, running_process->pid);
            
            // Preempt the process
            update_process_state(running_process, PROCESS_READY, state->current_time);
            
            // Add back to ready queue
            queue_enqueue(&state->ready_queue, running_process);
            
            // Clear running process
            state->scheduler.running_process = NULL;
            
            // Increment preemptions
            state->metrics.preemptions++;
        } else if ((config->scheduler_type == SCHEDULER_SRTF || 
                   config->scheduler_type == SCHEDULER_PRIORITY_PREEMPTIVE) && 
                  !queue_is_empty(&state->ready_queue)) {
            // Check for preemption in preemptive schedulers
            PCB* next_process = schedule_next_process(
                &state->scheduler,
                state->ready_queue.processes[0],
                state->ready_queue.size
            );
            
            bool should_preempt = false;
            
            if (config->scheduler_type == SCHEDULER_SRTF) {
                should_preempt = next_process->remaining_time < running_process->remaining_time;
            } else if (config->scheduler_type == SCHEDULER_PRIORITY_PREEMPTIVE) {
                should_preempt = next_process->priority < running_process->priority;
            }
            
            if (should_preempt) {
                // Preempt the current process
                printf("Time %d: Process %d preempted by Process %d\n", 
                       state->current_time, running_process->pid, next_process->pid);
                
                // Update state of current process
                update_process_state(running_process, PROCESS_READY, state->current_time);
                
                // Add current process back to ready queue
                queue_enqueue(&state->ready_queue, running_process);
                
                // Remove next process from ready queue
                queue_remove_by_pid(&state->ready_queue, next_process->pid);
                
                // Set next process as running
                state->scheduler.running_process = next_process;
                
                // Update state of next process
                update_process_state(next_process, PROCESS_RUNNING, state->current_time);
                
                // Increment preemptions and context switches
                state->metrics.preemptions++;
                state->metrics.context_switches++;
            }
        }
    }
    
    // Increment current time
    state->current_time++;
    state->scheduler.current_time = state->current_time;
    
    // Check if simulation should end
    if (state->current_time >= config->simulation_duration || 
        state->finished_queue.size >= config->num_processes) {
        state->simulation_complete = true;
        return false;
    }
    
    return true;
}

/**
 * Check if simulation is complete
 * 
 * @param state Pointer to the simulation state
 * @param config Pointer to the simulation configuration
 * @return true if simulation is complete, false otherwise
 */
bool simulation_is_complete(SimulationState* state, SimulationConfig* config) {
    if (state == NULL || config == NULL) return true;
    
    // Simulation is complete if:
    // 1. All processes have finished, or
    // 2. Maximum simulation duration has been reached
    return state->simulation_complete || 
           state->finished_queue.size >= config->num_processes || 
           state->current_time >= config->simulation_duration;
}

/**
 * Clean up simulation resources
 * 
 * @param state Pointer to the simulation state
 */
void simulation_cleanup(SimulationState* state) {
    if (state == NULL) return;
    
    // Free allocated memory
    if (state->processes != NULL) {
        free(state->processes);
        state->processes = NULL;
    }
    
    // Clear queues
    queue_clear(&state->ready_queue);
    queue_clear(&state->waiting_queue);
    queue_clear(&state->finished_queue);
}

/**
 * Print simulation results
 * 
 * @param state Pointer to the simulation state
 * @param config Pointer to the simulation configuration
 */
void simulation_print_results(SimulationState* state, SimulationConfig* config) {
    if (state == NULL || config == NULL) return;
    
    // Print scheduler metrics
    metrics_print(&state->metrics, config->scheduler_type);
    
    // Print process details
    printf("\nProcess Details:\n");
    printf("%-5s %-15s %-8s %-10s %-12s %-12s %-15s %-12s\n",
           "PID", "Name", "Priority", "Burst Time", "Waiting Time", 
           "Response Time", "Turnaround Time", "Completion");
    printf("---------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < config->num_processes; i++) {
        if (state->processes[i].state == PROCESS_TERMINATED) {
            process_print_metrics(&state->processes[i]);
        }
    }
    
    printf("---------------------------------------------------------------------------------\n");
}

/**
 * Export simulation results to CSV
 * 
 * @param state Pointer to the simulation state
 * @param config Pointer to the simulation configuration
 * @param filename Name of the CSV file
 */
void simulation_export_results(SimulationState* state, SimulationConfig* config, const char* filename) {
    if (state == NULL || config == NULL || filename == NULL) return;
    
    // Export scheduler metrics
    metrics_export_csv(&state->metrics, config->scheduler_type, filename);
    
    // Export process details
    char process_filename[256];
    snprintf(process_filename, sizeof(process_filename), "%s_processes.csv", filename);
    
    FILE* file = fopen(process_filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s for writing\n", process_filename);
        return;
    }
    
    // Write CSV header
    fprintf(file, "PID,Name,Priority,BurstTime,WaitingTime,ResponseTime,TurnaroundTime,CompletionTime\n");
    
    // Write process details
    for (int i = 0; i < config->num_processes; i++) {
        if (state->processes[i].state == PROCESS_TERMINATED) {
            fprintf(file, "%d,%s,%d,%d,%d,%d,%d,%d\n",
                    state->processes[i].pid,
                    state->processes[i].name,
                    state->processes[i].priority,
                    state->processes[i].burst_time,
                    state->processes[i].waiting_time,
                    state->processes[i].response_time,
                    state->processes[i].turnaround_time,
                    state->processes[i].completion_time);
        }
    }
    
    fclose(file);
    printf("Process details exported to %s\n", process_filename);
}

/**
 * Run multiple simulations with different schedulers and compare results
 * 
 * @param config Pointer to the simulation configuration
 * @param scheduler_types Array of scheduler types to compare
 * @param num_schedulers Number of schedulers to compare
 * @param base_filename Base filename for CSV export
 */
void simulation_compare_schedulers(SimulationConfig* config, SchedulerType* scheduler_types, 
                                  int num_schedulers, const char* base_filename) {
    if (config == NULL || scheduler_types == NULL || num_schedulers <= 0) return;
    
    // Array to store metrics for each scheduler
    SchedulerMetrics* all_metrics = (SchedulerMetrics*)malloc(num_schedulers * sizeof(SchedulerMetrics));
    if (all_metrics == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for metrics\n");
        return;
    }
    
    // Run simulation for each scheduler
    for (int i = 0; i < num_schedulers; i++) {
        // Create a copy of the configuration
        SimulationConfig scheduler_config = *config;
        scheduler_config.scheduler_type = scheduler_types[i];
        
        // Create simulation state
        SimulationState state;
        simulation_init(&state, &scheduler_config);
        
        // Generate processes (same for all schedulers)
        simulation_generate_processes(&state, &scheduler_config);
        
        // Run simulation
        simulation_run(&state, &scheduler_config);
        
        // Store metrics
        all_metrics[i] = state.metrics;
        
        // Print results
        printf("\n\n");
        printf("Results for %s scheduler:\n", 
               scheduler_types[i] == SCHEDULER_FCFS ? "FCFS" :
               scheduler_types[i] == SCHEDULER_SJF ? "SJF" :
               scheduler_types[i] == SCHEDULER_SRTF ? "SRTF" :
               scheduler_types[i] == SCHEDULER_RR ? "Round Robin" :
               scheduler_types[i] == SCHEDULER_PRIORITY ? "Priority" :
               scheduler_types[i] == SCHEDULER_PRIORITY_PREEMPTIVE ? "Preemptive Priority" :
               scheduler_types[i] == SCHEDULER_AI ? "AI-based" : "Unknown");
        simulation_print_results(&state, &scheduler_config);
        
        // Export results
        char filename[256];
        snprintf(filename, sizeof(filename), "%s_%s", base_filename,
                 scheduler_types[i] == SCHEDULER_FCFS ? "fcfs" :
                 scheduler_types[i] == SCHEDULER_SJF ? "sjf" :
                 scheduler_types[i] == SCHEDULER_SRTF ? "srtf" :
                 scheduler_types[i] == SCHEDULER_RR ? "rr" :
                 scheduler_types[i] == SCHEDULER_PRIORITY ? "priority" :
                 scheduler_types[i] == SCHEDULER_PRIORITY_PREEMPTIVE ? "priority_preemptive" :
                 scheduler_types[i] == SCHEDULER_AI ? "ai" : "unknown");
        simulation_export_results(&state, &scheduler_config, filename);
        
        // Clean up
        simulation_cleanup(&state);
    }
    
    // Compare schedulers
    printf("\n\n");
    printf("Comparing schedulers:\n");
    
    for (int i = 0; i < num_schedulers; i++) {
        for (int j = i + 1; j < num_schedulers; j++) {
            metrics_compare(&all_metrics[i], scheduler_types[i], 
                           &all_metrics[j], scheduler_types[j]);
        }
    }
    
    // Export comparison to CSV
    FILE* file = fopen("scheduler_comparison.csv", "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file scheduler_comparison.csv for writing\n");
        free(all_metrics);
        return;
    }
    
    // Write CSV header
    fprintf(file, "Scheduler,AvgWaitingTime,AvgTurnaroundTime,AvgResponseTime,");
    fprintf(file, "CompletedProcesses,Throughput,CPUUtilization,");
    fprintf(file, "WaitingTimeVariance,ContextSwitches,Preemptions,TotalTime\n");
    
    // Write metrics for each scheduler
    for (int i = 0; i < num_schedulers; i++) {
        // Write scheduler type
        switch (scheduler_types[i]) {
            case SCHEDULER_FCFS:
                fprintf(file, "FCFS,");
                break;
            case SCHEDULER_SJF:
                fprintf(file, "SJF,");
                break;
            case SCHEDULER_SRTF:
                fprintf(file, "SRTF,");
                break;
            case SCHEDULER_RR:
                fprintf(file, "RR,");
                break;
            case SCHEDULER_PRIORITY:
                fprintf(file, "Priority_NonPreemptive,");
                break;
            case SCHEDULER_PRIORITY_PREEMPTIVE:
                fprintf(file, "Priority_Preemptive,");
                break;
            case SCHEDULER_AI:
                fprintf(file, "AI_Based,");
                break;
            default:
                fprintf(file, "Unknown,");
                break;
        }
        
        // Write metrics
        fprintf(file, "%.2f,%.2f,%.2f,%d,%.4f,%.2f,%.2f,%.0f,%.0f,%d\n",
                all_metrics[i].avg_waiting_time,
                all_metrics[i].avg_turnaround_time,
                all_metrics[i].avg_response_time,
                all_metrics[i].completed_processes,
                all_metrics[i].throughput,
                all_metrics[i].cpu_utilization,
                all_metrics[i].waiting_time_variance,
                all_metrics[i].context_switches,
                all_metrics[i].preemptions,
                all_metrics[i].total_time);
    }
    
    fclose(file);
    printf("Scheduler comparison exported to scheduler_comparison.csv\n");
    
    // Clean up
    free(all_metrics);
}