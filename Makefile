# Makefile for AI CPU Scheduler project

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99
LDFLAGS = -lm

# Source files and object files
SRCS = main.c scheduler.c process.c queue.c metrics.c simulation.c
OBJS = $(SRCS:.c=.o)

# Target executable
TARGET = ai_cpu_scheduler

# Default target
all: $(TARGET)

# Linking rule
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compilation rule
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Dependencies
main.o: main.c scheduler.h process.h queue.h metrics.h simulation.h
scheduler.o: scheduler.c scheduler.h process.h
process.o: process.c process.h scheduler.h
queue.o: queue.c queue.h scheduler.h
metrics.o: metrics.c metrics.h scheduler.h queue.h
simulation.o: simulation.c simulation.h scheduler.h process.h queue.h metrics.h

# Clean rule
clean:
	rm -f $(OBJS) $(TARGET)

# Run rule
run: $(TARGET)
	./$(TARGET)

# Run with comparison of all schedulers
run-compare: $(TARGET)
	./$(TARGET) --compare

# Run with specific scheduler
run-fcfs: $(TARGET)
	./$(TARGET) --algorithm fcfs

run-sjf: $(TARGET)
	./$(TARGET) --algorithm sjf

run-srtf: $(TARGET)
	./$(TARGET) --algorithm srtf

run-rr: $(TARGET)
	./$(TARGET) --algorithm rr

run-priority: $(TARGET)
	./$(TARGET) --algorithm priority

run-priority-preemptive: $(TARGET)
	./$(TARGET) --algorithm priority_preemptive

run-ai: $(TARGET)
	./$(TARGET) --algorithm ai

# Help rule
help:
	@echo "AI CPU Scheduler Makefile"
	@echo "Available targets:"
	@echo "  all              Build the project (default)"
	@echo "  clean            Remove object files and executable"
	@echo "  run              Run the simulation with default settings"
	@echo "  run-compare      Run and compare all scheduling algorithms"
	@echo "  run-fcfs         Run with First Come First Serve scheduler"
	@echo "  run-sjf          Run with Shortest Job First scheduler"
	@echo "  run-srtf         Run with Shortest Remaining Time First scheduler"
	@echo "  run-rr           Run with Round Robin scheduler"
	@echo "  run-priority     Run with Priority (non-preemptive) scheduler"
	@echo "  run-priority-preemptive  Run with Priority (preemptive) scheduler"
	@echo "  run-ai           Run with AI-based scheduler (Phase 3)"
	@echo "  help             Display this help message"

.PHONY: all clean run run-compare run-fcfs run-sjf run-srtf run-rr run-priority run-priority-preemptive run-ai help