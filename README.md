# Scheduler

A single CPU core task scheduler implementation that provides functionality for creating, managing, and running scheduled tasks.

## Features

- **Task Creation & Management**: Create and manage scheduled tasks with custom operations and intervals
- **Priority Queue**: Uses a heap-based priority queue for efficient task ordering
- **Unique Identifiers**: Each task has a unique identifier (UID) for tracking and removal
- **Task Execution**: Run tasks at specified intervals with automatic rescheduling
- **Task Control**: Start, stop, pause, and resume task execution

## Supported Operations

- `SchedulerCreate()` - Create a new scheduler
- `SchedulerDestroy()` - Destroy scheduler and free resources
- `SchedulerRun()` - Run the scheduler
- `SchedulerStop()` - Stop the scheduler
- `SchedulerAddTask()` - Add a task to the scheduler
- `SchedulerRemoveTask()` - Remove a task by UID
- `SchedulerClear()` - Clear all tasks
- `SchedulerSize()` - Get number of tasks
- `SchedulerIsEmpty()` - Check if scheduler is empty

## Building

### Prerequisites
- GCC compiler
- Standard C libraries (POSIX)

### Compile
```bash
make test
```

### Run Tests
```bash
make run
```

### Clean Build Files
```bash
make clean
```

## Project Structure

```
scheduler/
├── include/          # Header files
│   ├── scheduler.h   # Main scheduler API
│   ├── task.h        # Task structure and operations
│   ├── heap_pq.h     # Priority queue interface
│   ├── uid.h         # Unique identifier
│   ├── vector.h      # Vector data structure
│   ├── test_utils.h  # Test utilities
│   └── utils.h       # Utility functions
├── src/              # Implementation files
│   ├── scheduler.c
│   ├── task.c
│   ├── heap_pq.c
│   ├── uid.c
│   ├── vector.c
│   └── utils.c
├── test/             # Test files
│   └── scheduler_test.c
└── Makefile
```

## Dependencies

- **heap_pq**: Priority queue implementation based on binary heap
- **task**: Task structure with operation function and scheduling info
- **uid**: Unique identifier generation and comparison
- **vector**: Dynamic array for internal data structures
- **utils**: Logging and utility functions

## Usage Example

```c
#include "scheduler.h"

int my_task_operation(void *params) {
    // Task implementation
    return 0;  // 0 to continue, non-zero to stop
}

int main() {
    sched_ty *scheduler = SchedulerCreate();
    
    // Add a task that runs every 5 seconds
    uid_ty task_uid = SchedulerAddTask(scheduler, 
                                       my_task_operation, 
                                       NULL, 
                                       5);
    
    // Run scheduler
    SchedulerRun(scheduler);
    
    // Cleanup
    SchedulerDestroy(scheduler);
    return 0;
}
```

## Author

Daniel Salame

## Notes

- Undefined behavior occurs if scheduler is NULL
- Tasks must return 0 to continue running, non-zero to remove themselves
- The scheduler runs on a single CPU core
