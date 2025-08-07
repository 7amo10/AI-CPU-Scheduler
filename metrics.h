/**
 * metrics.h
 * Header file for performance metrics collection in the AI CPU Scheduler project
 * Contains data structures and function declarations for metrics collection and analysis
 */

#ifndef METRICS_H
#define METRICS_H

#include "scheduler.h"
#include "queue.h"

/* Metrics Structure */
typedef struct {
    // Time-based metrics
    float avg_waiting_time;      // Average waiting time
    float avg_turnaround_time;   // Average turnaround time
    float avg_response_time;     // Average response time
    
    // Throughput metrics
    int completed_processes;     // Number of completed processes
    float throughput;            // Processes completed per unit time
    
    // Resource utilization metrics
    float cpu_utilization;       // Percentage of time CPU was busy
    
    // Fairness metrics
    float waiting_time_variance; // Variance in waiting times
    
    // Additional metrics for AI evaluation
    float context_switches;      // Number of context switches
    float preemptions;           // Number of preemptions
    
    // Simulation time
    int total_time;              // Total simulation time
} SchedulerMetrics;

/* Function Declarations */

// Initialize metrics structure
void metrics_init(SchedulerMetrics* metrics);

// Update metrics with a completed process
void metrics_update_with_process(SchedulerMetrics* metrics, PCB* process);

// Calculate final metrics after simulation
void metrics_calculate(SchedulerMetrics* metrics, PCB* processes, int process_count, int total_time);

// Print metrics summary
void metrics_print(SchedulerMetrics* metrics, SchedulerType scheduler_type);

// Compare metrics between two schedulers
void metrics_compare(SchedulerMetrics* metrics1, SchedulerType type1, 
                    SchedulerMetrics* metrics2, SchedulerType type2);

// Export metrics to CSV file
void metrics_export_csv(SchedulerMetrics* metrics, SchedulerType scheduler_type, const char* filename);

// Calculate waiting time variance (for fairness evaluation)
float calculate_waiting_time_variance(PCB* processes, int process_count, float avg_waiting_time);

#endif /* METRICS_H */