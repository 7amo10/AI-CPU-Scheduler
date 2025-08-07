/**
 * main.c
 * Main entry point for the AI CPU Scheduler project
 * Initializes and runs the simulation with different scheduling algorithms
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "scheduler.h"
#include "process.h"
#include "queue.h"
#include "metrics.h"
#include "simulation.h"

// Function to print usage information
void print_usage(const char* program_name) {
    printf("Usage: %s [options]\n", program_name);
    printf("Options:\n");
    printf("  -h, --help                 Display this help message\n");
    printf("  -n, --num-processes N      Set number of processes (default: 10)\n");
    printf("  -b, --max-burst-time N     Set maximum burst time (default: 20)\n");
    printf("  -p, --max-priority N       Set maximum priority (default: 10)\n");
    printf("  -q, --time-quantum N       Set time quantum for Round Robin (default: 2)\n");
    printf("  -d, --duration N           Set simulation duration (default: 100)\n");
    printf("  -s, --seed N               Set random seed (default: current time)\n");
    printf("  -a, --algorithm TYPE       Set scheduler algorithm (default: fcfs)\n");
    printf("                             TYPE can be: fcfs, sjf, srtf, rr, priority, priority_preemptive, ai\n");
    printf("  -c, --compare              Compare all scheduling algorithms\n");
    printf("  -o, --output FILENAME      Export results to CSV (default: results.csv)\n");
}

// Function to parse command line arguments
void parse_args(int argc, char* argv[], SimulationConfig* config, bool* compare_all, char* output_filename) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            exit(EXIT_SUCCESS);
        } else if (strcmp(argv[i], "-n") == 0 || strcmp(argv[i], "--num-processes") == 0) {
            if (i + 1 < argc) {
                config->num_processes = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "-b") == 0 || strcmp(argv[i], "--max-burst-time") == 0) {
            if (i + 1 < argc) {
                config->max_burst_time = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "-p") == 0 || strcmp(argv[i], "--max-priority") == 0) {
            if (i + 1 < argc) {
                config->max_priority = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "-q") == 0 || strcmp(argv[i], "--time-quantum") == 0) {
            if (i + 1 < argc) {
                config->time_quantum = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--duration") == 0) {
            if (i + 1 < argc) {
                config->simulation_duration = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--seed") == 0) {
            if (i + 1 < argc) {
                config->random_seed = false;
                config->seed = atoi(argv[++i]);
            }
        } else if (strcmp(argv[i], "-a") == 0 || strcmp(argv[i], "--algorithm") == 0) {
            if (i + 1 < argc) {
                i++;
                if (strcmp(argv[i], "fcfs") == 0) {
                    config->scheduler_type = SCHEDULER_FCFS;
                } else if (strcmp(argv[i], "sjf") == 0) {
                    config->scheduler_type = SCHEDULER_SJF;
                } else if (strcmp(argv[i], "srtf") == 0) {
                    config->scheduler_type = SCHEDULER_SRTF;
                } else if (strcmp(argv[i], "rr") == 0) {
                    config->scheduler_type = SCHEDULER_RR;
                } else if (strcmp(argv[i], "priority") == 0) {
                    config->scheduler_type = SCHEDULER_PRIORITY;
                } else if (strcmp(argv[i], "priority_preemptive") == 0) {
                    config->scheduler_type = SCHEDULER_PRIORITY_PREEMPTIVE;
                } else if (strcmp(argv[i], "ai") == 0) {
                    config->scheduler_type = SCHEDULER_AI;
                } else {
                    fprintf(stderr, "Error: Unknown scheduler algorithm: %s\n", argv[i]);
                    print_usage(argv[0]);
                    exit(EXIT_FAILURE);
                }
            }
        } else if (strcmp(argv[i], "-c") == 0 || strcmp(argv[i], "--compare") == 0) {
            *compare_all = true;
        } else if (strcmp(argv[i], "-o") == 0 || strcmp(argv[i], "--output") == 0) {
            if (i + 1 < argc) {
                strcpy(output_filename, argv[++i]);
            }
        } else {
            fprintf(stderr, "Error: Unknown option: %s\n", argv[i]);
            print_usage(argv[0]);
            exit(EXIT_FAILURE);
        }
    }
}

int main(int argc, char* argv[]) {
    // Initialize simulation configuration with default values
    SimulationConfig config;
    simulation_config_init(&config);
    
    // Parse command line arguments
    bool compare_all = false;
    char output_filename[256] = "results";
    parse_args(argc, argv, &config, &compare_all, output_filename);
    
    // Print simulation parameters
    printf("\n===== AI CPU Scheduler Simulation =====\n");
    printf("Number of processes: %d\n", config.num_processes);
    printf("Maximum burst time: %d\n", config.max_burst_time);
    printf("Maximum priority: %d\n", config.max_priority);
    printf("Time quantum for Round Robin: %d\n", config.time_quantum);
    printf("Simulation duration: %d\n", config.simulation_duration);
    printf("Random seed: %d\n", config.random_seed ? time(NULL) : config.seed);
    
    if (compare_all) {
        // Compare all scheduling algorithms
        printf("\nComparing all scheduling algorithms...\n");
        
        // Define all scheduler types to compare
        SchedulerType scheduler_types[] = {
            SCHEDULER_FCFS,
            SCHEDULER_SJF,
            SCHEDULER_SRTF,
            SCHEDULER_RR,
            SCHEDULER_PRIORITY,
            SCHEDULER_PRIORITY_PREEMPTIVE,
            SCHEDULER_AI  // Placeholder for Phase 3
        };
        
        // Run comparison
        simulation_compare_schedulers(&config, scheduler_types, 
                                     sizeof(scheduler_types) / sizeof(SchedulerType), 
                                     output_filename);
    } else {
        // Run simulation with selected scheduler
        printf("\nRunning simulation with ");
        switch (config.scheduler_type) {
            case SCHEDULER_FCFS:
                printf("First Come First Serve (FCFS)");
                break;
            case SCHEDULER_SJF:
                printf("Shortest Job First (SJF)");
                break;
            case SCHEDULER_SRTF:
                printf("Shortest Remaining Time First (SRTF)");
                break;
            case SCHEDULER_RR:
                printf("Round Robin (RR)");
                break;
            case SCHEDULER_PRIORITY:
                printf("Priority (Non-preemptive)");
                break;
            case SCHEDULER_PRIORITY_PREEMPTIVE:
                printf("Priority (Preemptive)");
                break;
            case SCHEDULER_AI:
                printf("AI-based Scheduler");
                break;
            default:
                printf("Unknown");
                break;
        }
        printf(" scheduler...\n");
        
        // Initialize simulation state
        SimulationState state;
        simulation_init(&state, &config);
        
        // Generate processes
        simulation_generate_processes(&state, &config);
        
        // Run simulation
        simulation_run(&state, &config);
        
        // Print results
        simulation_print_results(&state, &config);
        
        // Export results
        simulation_export_results(&state, &config, output_filename);
        
        // Clean up
        simulation_cleanup(&state);
    }
    
    printf("\nSimulation completed successfully.\n");
    
    return EXIT_SUCCESS;
}