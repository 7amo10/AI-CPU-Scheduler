/**
 * metrics.c
 * Implementation of performance metrics collection functions for the AI CPU Scheduler project
 */

#include "metrics.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/**
 * Initialize metrics structure
 * 
 * @param metrics Pointer to the metrics structure
 */
void metrics_init(SchedulerMetrics* metrics) {
    if (metrics == NULL) return;
    
    metrics->avg_waiting_time = 0.0f;
    metrics->avg_turnaround_time = 0.0f;
    metrics->avg_response_time = 0.0f;
    metrics->completed_processes = 0;
    metrics->throughput = 0.0f;
    metrics->cpu_utilization = 0.0f;
    metrics->waiting_time_variance = 0.0f;
    metrics->context_switches = 0.0f;
    metrics->preemptions = 0.0f;
    metrics->total_time = 0;
}

/**
 * Update metrics with a completed process
 * 
 * @param metrics Pointer to the metrics structure
 * @param process Pointer to the completed process
 */
void metrics_update_with_process(SchedulerMetrics* metrics, PCB* process) {
    if (metrics == NULL || process == NULL) return;
    
    // Only update metrics for completed processes
    if (process->state == PROCESS_TERMINATED) {
        metrics->completed_processes++;
        
        // Running sum for averages (will be divided by count later)
        metrics->avg_waiting_time += process->waiting_time;
        metrics->avg_turnaround_time += process->turnaround_time;
        
        if (process->response_time >= 0) {
            metrics->avg_response_time += process->response_time;
        }
        
        // Update total time if this process finished later than current total
        if (process->completion_time > metrics->total_time) {
            metrics->total_time = process->completion_time;
        }
    }
}

/**
 * Calculate final metrics after simulation
 * 
 * @param metrics Pointer to the metrics structure
 * @param processes Array of all processes
 * @param process_count Number of processes
 * @param total_time Total simulation time
 */
void metrics_calculate(SchedulerMetrics* metrics, PCB* processes, int process_count, int total_time) {
    if (metrics == NULL || processes == NULL || process_count <= 0) return;
    
    // Set total time
    metrics->total_time = total_time;
    
    // Calculate averages
    if (metrics->completed_processes > 0) {
        metrics->avg_waiting_time /= metrics->completed_processes;
        metrics->avg_turnaround_time /= metrics->completed_processes;
        metrics->avg_response_time /= metrics->completed_processes;
    }
    
    // Calculate throughput
    if (total_time > 0) {
        metrics->throughput = (float)metrics->completed_processes / total_time;
    }
    
    // Calculate CPU utilization
    int total_burst_time = 0;
    for (int i = 0; i < process_count; i++) {
        if (processes[i].state == PROCESS_TERMINATED) {
            total_burst_time += processes[i].burst_time;
        }
    }
    
    if (total_time > 0) {
        metrics->cpu_utilization = (float)total_burst_time / total_time * 100.0f;
        if (metrics->cpu_utilization > 100.0f) {
            metrics->cpu_utilization = 100.0f;  // Cap at 100%
        }
    }
    
    // Calculate waiting time variance for fairness evaluation
    metrics->waiting_time_variance = calculate_waiting_time_variance(
        processes, process_count, metrics->avg_waiting_time);
}

/**
 * Print metrics summary
 * 
 * @param metrics Pointer to the metrics structure
 * @param scheduler_type Type of scheduler used
 */
void metrics_print(SchedulerMetrics* metrics, SchedulerType scheduler_type) {
    if (metrics == NULL) return;
    
    printf("\n===== Scheduler Performance Metrics =====\n");
    
    // Print scheduler type
    printf("Scheduler Type: ");
    switch (scheduler_type) {
        case SCHEDULER_FCFS:
            printf("First Come First Serve (FCFS)\n");
            break;
        case SCHEDULER_SJF:
            printf("Shortest Job First (SJF)\n");
            break;
        case SCHEDULER_SRTF:
            printf("Shortest Remaining Time First (SRTF)\n");
            break;
        case SCHEDULER_RR:
            printf("Round Robin (RR)\n");
            break;
        case SCHEDULER_PRIORITY:
            printf("Priority (Non-preemptive)\n");
            break;
        case SCHEDULER_PRIORITY_PREEMPTIVE:
            printf("Priority (Preemptive)\n");
            break;
        case SCHEDULER_AI:
            printf("AI-based Scheduler\n");
            break;
        default:
            printf("Unknown\n");
            break;
    }
    
    printf("\n");
    printf("Time-based Metrics:\n");
    printf("  Average Waiting Time: %.2f time units\n", metrics->avg_waiting_time);
    printf("  Average Turnaround Time: %.2f time units\n", metrics->avg_turnaround_time);
    printf("  Average Response Time: %.2f time units\n", metrics->avg_response_time);
    
    printf("\n");
    printf("Throughput Metrics:\n");
    printf("  Completed Processes: %d\n", metrics->completed_processes);
    printf("  Throughput: %.4f processes/time unit\n", metrics->throughput);
    
    printf("\n");
    printf("Resource Utilization Metrics:\n");
    printf("  CPU Utilization: %.2f%%\n", metrics->cpu_utilization);
    
    printf("\n");
    printf("Fairness Metrics:\n");
    printf("  Waiting Time Variance: %.2f\n", metrics->waiting_time_variance);
    
    printf("\n");
    printf("Additional Metrics:\n");
    printf("  Context Switches: %.0f\n", metrics->context_switches);
    printf("  Preemptions: %.0f\n", metrics->preemptions);
    
    printf("\n");
    printf("Simulation Time: %d time units\n", metrics->total_time);
    
    printf("========================================\n\n");
}

/**
 * Compare metrics between two schedulers
 * 
 * @param metrics1 Pointer to the first metrics structure
 * @param type1 Type of the first scheduler
 * @param metrics2 Pointer to the second metrics structure
 * @param type2 Type of the second scheduler
 */
void metrics_compare(SchedulerMetrics* metrics1, SchedulerType type1, 
                    SchedulerMetrics* metrics2, SchedulerType type2) {
    if (metrics1 == NULL || metrics2 == NULL) return;
    
    printf("\n===== Scheduler Comparison =====\n");
    
    // Print scheduler types
    printf("Comparing: ");
    switch (type1) {
        case SCHEDULER_FCFS: printf("FCFS"); break;
        case SCHEDULER_SJF: printf("SJF"); break;
        case SCHEDULER_SRTF: printf("SRTF"); break;
        case SCHEDULER_RR: printf("RR"); break;
        case SCHEDULER_PRIORITY: printf("Priority (Non-preemptive)"); break;
        case SCHEDULER_PRIORITY_PREEMPTIVE: printf("Priority (Preemptive)"); break;
        case SCHEDULER_AI: printf("AI-based"); break;
        default: printf("Unknown"); break;
    }
    
    printf(" vs. ");
    
    switch (type2) {
        case SCHEDULER_FCFS: printf("FCFS"); break;
        case SCHEDULER_SJF: printf("SJF"); break;
        case SCHEDULER_SRTF: printf("SRTF"); break;
        case SCHEDULER_RR: printf("RR"); break;
        case SCHEDULER_PRIORITY: printf("Priority (Non-preemptive)"); break;
        case SCHEDULER_PRIORITY_PREEMPTIVE: printf("Priority (Preemptive)"); break;
        case SCHEDULER_AI: printf("AI-based"); break;
        default: printf("Unknown"); break;
    }
    
    printf("\n\n");
    
    // Compare waiting time
    float waiting_diff = metrics1->avg_waiting_time - metrics2->avg_waiting_time;
    float waiting_percent = 0.0f;
    if (metrics2->avg_waiting_time > 0) {
        waiting_percent = (waiting_diff / metrics2->avg_waiting_time) * 100.0f;
    }
    
    printf("Average Waiting Time:\n");
    printf("  %s: %.2f time units\n", 
           type1 == SCHEDULER_AI ? "AI-based" : "Traditional", 
           metrics1->avg_waiting_time);
    printf("  %s: %.2f time units\n", 
           type2 == SCHEDULER_AI ? "AI-based" : "Traditional", 
           metrics2->avg_waiting_time);
    printf("  Difference: %.2f time units (%.2f%%)\n", 
           waiting_diff, waiting_percent);
    
    // Compare turnaround time
    float turnaround_diff = metrics1->avg_turnaround_time - metrics2->avg_turnaround_time;
    float turnaround_percent = 0.0f;
    if (metrics2->avg_turnaround_time > 0) {
        turnaround_percent = (turnaround_diff / metrics2->avg_turnaround_time) * 100.0f;
    }
    
    printf("\nAverage Turnaround Time:\n");
    printf("  %s: %.2f time units\n", 
           type1 == SCHEDULER_AI ? "AI-based" : "Traditional", 
           metrics1->avg_turnaround_time);
    printf("  %s: %.2f time units\n", 
           type2 == SCHEDULER_AI ? "AI-based" : "Traditional", 
           metrics2->avg_turnaround_time);
    printf("  Difference: %.2f time units (%.2f%%)\n", 
           turnaround_diff, turnaround_percent);
    
    // Compare throughput
    float throughput_diff = metrics1->throughput - metrics2->throughput;
    float throughput_percent = 0.0f;
    if (metrics2->throughput > 0) {
        throughput_percent = (throughput_diff / metrics2->throughput) * 100.0f;
    }
    
    printf("\nThroughput:\n");
    printf("  %s: %.4f processes/time unit\n", 
           type1 == SCHEDULER_AI ? "AI-based" : "Traditional", 
           metrics1->throughput);
    printf("  %s: %.4f processes/time unit\n", 
           type2 == SCHEDULER_AI ? "AI-based" : "Traditional", 
           metrics2->throughput);
    printf("  Difference: %.4f processes/time unit (%.2f%%)\n", 
           throughput_diff, throughput_percent);
    
    // Compare CPU utilization
    float utilization_diff = metrics1->cpu_utilization - metrics2->cpu_utilization;
    
    printf("\nCPU Utilization:\n");
    printf("  %s: %.2f%%\n", 
           type1 == SCHEDULER_AI ? "AI-based" : "Traditional", 
           metrics1->cpu_utilization);
    printf("  %s: %.2f%%\n", 
           type2 == SCHEDULER_AI ? "AI-based" : "Traditional", 
           metrics2->cpu_utilization);
    printf("  Difference: %.2f percentage points\n", utilization_diff);
    
    printf("\n==============================\n\n");
}

/**
 * Export metrics to CSV file
 * 
 * @param metrics Pointer to the metrics structure
 * @param scheduler_type Type of scheduler used
 * @param filename Name of the CSV file
 */
void metrics_export_csv(SchedulerMetrics* metrics, SchedulerType scheduler_type, const char* filename) {
    if (metrics == NULL || filename == NULL) return;
    
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s for writing\n", filename);
        return;
    }
    
    // Write CSV header
    fprintf(file, "Scheduler,AvgWaitingTime,AvgTurnaroundTime,AvgResponseTime,");
    fprintf(file, "CompletedProcesses,Throughput,CPUUtilization,");
    fprintf(file, "WaitingTimeVariance,ContextSwitches,Preemptions,TotalTime\n");
    
    // Write scheduler type
    switch (scheduler_type) {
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
            metrics->avg_waiting_time,
            metrics->avg_turnaround_time,
            metrics->avg_response_time,
            metrics->completed_processes,
            metrics->throughput,
            metrics->cpu_utilization,
            metrics->waiting_time_variance,
            metrics->context_switches,
            metrics->preemptions,
            metrics->total_time);
    
    fclose(file);
    printf("Metrics exported to %s\n", filename);
}

/**
 * Calculate waiting time variance (for fairness evaluation)
 * 
 * @param processes Array of all processes
 * @param process_count Number of processes
 * @param avg_waiting_time Average waiting time
 * @return Variance in waiting times
 */
float calculate_waiting_time_variance(PCB* processes, int process_count, float avg_waiting_time) {
    if (processes == NULL || process_count <= 0) return 0.0f;
    
    float sum_squared_diff = 0.0f;
    int completed_count = 0;
    
    for (int i = 0; i < process_count; i++) {
        if (processes[i].state == PROCESS_TERMINATED) {
            float diff = processes[i].waiting_time - avg_waiting_time;
            sum_squared_diff += diff * diff;
            completed_count++;
        }
    }
    
    if (completed_count <= 1) return 0.0f;
    
    return sum_squared_diff / completed_count;
}