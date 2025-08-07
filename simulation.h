/**
 * simulation.h
 * Header file for simulation environment in the AI CPU Scheduler project
 * Contains data structures and function declarations for simulation setup and execution
 */

#ifndef SIMULATION_H
#define SIMULATION_H

#include "scheduler.h"
#include "process.h"
#include "queue.h"
#include "metrics.h"

/* Simulation Configuration */
typedef struct {
    int num_processes;           // Number of processes to simulate
    int max_burst_time;          // Maximum burst time for random processes
    int max_priority;            // Maximum priority for random processes
    int time_quantum;            // Time quantum for Round Robin
    int simulation_duration;     // Maximum simulation duration
    bool random_seed;            // Whether to use a random seed
    int seed;                    // Seed for random number generation
    SchedulerType scheduler_type; // Type of scheduler to use
} SimulationConfig;

/* Simulation State */
typedef struct {
    PCB* processes;              // Array of all processes
    ProcessQueue ready_queue;    // Queue of ready processes
    ProcessQueue waiting_queue;  // Queue of waiting processes
    ProcessQueue finished_queue; // Queue of finished processes
    SchedulerContext scheduler;  // Scheduler context
    SchedulerMetrics metrics;    // Performance metrics
    int current_time;            // Current simulation time
    int next_pid;                // Next process ID to assign
    bool simulation_complete;    // Whether simulation is complete
} SimulationState;

/* Function Declarations */

// Initialize simulation configuration with default values
void simulation_config_init(SimulationConfig* config);

// Initialize simulation state
void simulation_init(SimulationState* state, SimulationConfig* config);

// Generate processes for simulation
void simulation_generate_processes(SimulationState* state, SimulationConfig* config);

// Run the simulation
void simulation_run(SimulationState* state, SimulationConfig* config);

// Run a single time step of the simulation
bool simulation_step(SimulationState* state, SimulationConfig* config);

// Check if simulation is complete
bool simulation_is_complete(SimulationState* state, SimulationConfig* config);

// Clean up simulation resources
void simulation_cleanup(SimulationState* state);

// Print simulation results
void simulation_print_results(SimulationState* state, SimulationConfig* config);

// Export simulation results to CSV
void simulation_export_results(SimulationState* state, SimulationConfig* config, const char* filename);

// Run multiple simulations with different schedulers and compare results
void simulation_compare_schedulers(SimulationConfig* config, SchedulerType* scheduler_types, 
                                  int num_schedulers, const char* base_filename);

#endif /* SIMULATION_H */