## Linux CFS Scheduler Simulator

This project is a simulation of the Completely Fair Scheduler (CFS), a process scheduling algorithm used in the Linux kernel. The simulation demonstrates how CFS manages CPU-bound and I/O-bound tasks by maintaining fairness and prioritizing tasks based on their vruntime and weight(priority).

Overview
--------

The Completely Fair Scheduler (CFS) is designed to give fair CPU time to all tasks using a virtual runtime (vruntime) metric. Tasks with lower vruntime are scheduled first. Tasks with higher priority (higher weight) get more CPU time.

This simulation shows a simplified version of CFS with two types of tasks:
- CPU-bound tasks: Mostly use the CPU.
- I/O-bound tasks: Frequently wait for I/O operations.

Key Concepts
------------

### CFS Parameters

- **Weight**: Priority value for each task. Higher weight means higher priority.
  - Formula: weight = NICE_0_LOAD / (priority + 1)
  - NICE_0_LOAD is a constant (1024 in this simulation).
  - NICE_0_LOAD is a constant used in the Completely Fair Scheduler to calculate task weights.

- **vruntime**: Virtual runtime of a task.
  - Updated as: vruntime += (executed_time * NICE_0_LOAD) / weight
  - Higher priority tasks increase vruntime more slowly.

- **Runqueue**: A priority queue (min-heap) sorted by vruntime. The task with the smallest vruntime runs next.

Scheduling Logic
----------------

- **CPU-bound tasks**:
  - Run for a fixed time slice (1 ms).
  - Update vruntime based on executed time and weight.
  - Reduce remaining CPU burst time.
  - If still not finished, put back in runqueue.

- **I/O-bound tasks**:
  - Simulate I/O wait by sleeping for 10 ms.
  - Penalize vruntime for the I/O wait time.
  - Run for a short time slice (1 ms) after I/O completes.
  - If not finished, put back in runqueue.

Simulation Details
------------------

### CPU-Bound Tasks

- Tasks mainly using CPU.
- Each task has:
  - cpu_burst_time: total CPU time required.
  - priority: affects weight.
- Execution:
  - Run 1 ms slice.
  - Update vruntime and reduce cpu_burst_time.
  - Requeue if cpu_burst_time > 0.

### I/O-Bound Tasks

- Tasks frequently waiting for I/O.
- Each task has:
  - cpu_burst_time: total CPU time required.
  - priority: affects weight.
  - iowait: simulated I/O wait time (10 ms).
- Execution:
  - Sleep for iowait (simulate I/O wait).
  - Increase vruntime as penalty.
  - Run 1 ms slice after I/O wait.
  - Requeue if cpu_burst_time > 0.

How It Works
------------

1. **Initialization**:
   - All tasks added to the runqueue with initial vruntime.
   - Tasks classified as CPU-bound or I/O-bound.

2. **Scheduling loop**:
   - Pick task with lowest vruntime.
   - If CPU-bound:
     - Run 1 ms.
     - Update vruntime and reduce burst time.
     - Requeue if needed.
   - If I/O-bound:
     - Sleep for 10 ms (simulate I/O wait).
     - Penalize vruntime.
     - Run 1 ms.
     - Requeue if needed.

3. **Termination**:
   - Simulation ends when all tasks finish their CPU burst time.

### Steps to Run

```bash
git clone https://github.com/Sudhamsh37/CFS-Scheduler
cd cfs scheduler

# Create virtual environment for Python plotting
python -m venv /venv   
source myvenv/bin/activate

# Build the C++ project
mkdir -p build
cd build
cmake ..
make

# Run the scheduler simulation
./cfs_scheduler

# Run the plot script
cd ..
python3 plot.py


