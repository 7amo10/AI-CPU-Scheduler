# AI CPU Scheduler

An intelligent CPU scheduler that uses machine learning to optimize process scheduling decisions. This project implements traditional scheduling algorithms as a baseline and integrates an AI-based scheduler for improved performance.

## Project Overview

The AI CPU Scheduler project is divided into four phases:

### Phase 1: CPU Scheduler Framework (Current Phase)

- Basic scheduler structure (PCB, queue management, context switching)
- Implementation of traditional scheduling algorithms:
  - First-Come-First-Serve (FCFS)
  - Shortest Job First (SJF)
  - Shortest Remaining Time First (SRTF)
  - Round Robin (RR)
  - Priority Scheduling (non-preemptive and preemptive)
- Monitoring and metrics collection
- Simulation environment for testing and evaluation

### Phase 2: Machine Learning Model Development (Future)

- Data collection from traditional schedulers
- Model selection and architecture design
- Training infrastructure
- Model training and fine-tuning

### Phase 3: Model Export and C Integration (Future)

- Model export and optimization
- C inference engine implementation
- Integration with scheduler
- Continuous learning mechanism

### Phase 4: Testing and Optimization (Future)

- Performance benchmarking
- Optimization for speed and resource usage
- Robustness testing
- Comparison with traditional algorithms

## Building the Project

To build the project, use the provided Makefile:

```bash
make
```

This will compile all source files and create the `ai_cpu_scheduler` executable.

## Running the Simulation

You can run the simulation with different scheduling algorithms:

```bash
# Run with default settings (FCFS)
make run

# Compare all scheduling algorithms
make run-compare

# Run with specific scheduler
make run-fcfs
make run-sjf
make run-srtf
make run-rr
make run-priority
make run-priority-preemptive
make run-ai  # Placeholder for Phase 3
```

### Command Line Options

You can also run the executable directly with various options:

```bash
./ai_cpu_scheduler [options]
```

Options:
- `-h, --help`: Display help message
- `-n, --num-processes N`: Set number of processes (default: 10)
- `-b, --max-burst-time N`: Set maximum burst time (default: 20)
- `-p, --max-priority N`: Set maximum priority (default: 10)
- `-q, --time-quantum N`: Set time quantum for Round Robin (default: 2)
- `-d, --duration N`: Set simulation duration (default: 100)
- `-s, --seed N`: Set random seed (default: current time)
- `-a, --algorithm TYPE`: Set scheduler algorithm (default: fcfs)
  - TYPE can be: fcfs, sjf, srtf, rr, priority, priority_preemptive, ai
- `-c, --compare`: Compare all scheduling algorithms
- `-o, --output FILENAME`: Export results to CSV (default: results.csv)

## Project Structure

- `scheduler.h/c`: Core scheduler implementation
- `process.h/c`: Process control block management
- `queue.h/c`: Process queue management
- `metrics.h/c`: Performance metrics collection and analysis
- `simulation.h/c`: Simulation environment
- `main.c`: Entry point and command-line interface
- `Makefile`: Build configuration

## Performance Metrics

The simulation collects and analyzes various performance metrics:

- **Time-based Metrics**:
  - Average Waiting Time
  - Average Turnaround Time
  - Average Response Time

- **Throughput Metrics**:
  - Completed Processes
  - Throughput (processes/time unit)

- **Resource Utilization Metrics**:
  - CPU Utilization

- **Fairness Metrics**:
  - Waiting Time Variance

- **Additional Metrics**:
  - Context Switches
  - Preemptions

## Future Work (Phases 2-4)

The next phases of the project will focus on:

1. **Developing the AI Model**:
   - Collecting training data from simulation runs
   - Designing and training a reinforcement learning model
   - Fine-tuning the model for optimal scheduling decisions

2. **Integrating the AI Model with C**:
   - Exporting the trained model to a format usable in C
   - Implementing a lightweight inference engine
   - Integrating the model with the scheduler

3. **Testing and Optimization**:
   - Benchmarking against traditional algorithms
   - Optimizing for performance and resource usage
   - Ensuring robustness under various workloads


