Write the program to simulate Preemptive Shortest Job First (SJF) -scheduling. The arrival time and 
first CPU-burst for different n number of processes should be input to the algorithm. Assume the 
fixed IO waiting time (2 units). The next CPU-burst should be generated randomly. The output should 
give Gantt chart, turnaround time and waiting time for each process. Also find the average waiting 
time and turnaround time.

import random

class Process:
    def __init__(self, pid, arrival, first_burst):
        self.pid = pid
        self.arrival = arrival
        self.cpu_bursts = [first_burst]
        self.burst_index = 0
        self.remaining_time = first_burst
        self.io_wait = 0
        self.completed = False
        self.start_time = None
        self.completion_time = None
        self.waiting_time = 0
        self.last_run_time = arrival

def generate_next_burst():
    # Generate next CPU burst randomly between 1 and 10
    return random.randint(1, 10)

def preemptive_sjf(processes):
    time = 0
    ready_queue = []
    gantt_chart = []
    n = len(processes)
    completed = 0
    current_process = None

    while completed < n:
        # Add newly arrived processes to ready_queue
        for p in processes:
            if p.arrival == time:
                ready_queue.append(p)

        # If running process is done with current burst
        if current_process and current_process.remaining_time == 0:
            # Move to IO if more bursts or mark complete
            if current_process.burst_index < len(current_process.cpu_bursts) - 1:
                current_process.io_wait = 2  # fixed IO wait
                current_process.burst_index += 1
                current_process.remaining_time = current_process.cpu_bursts[current_process.burst_index]
                current_process.arrival = time + 2  # Will be ready after IO
                ready_queue.remove(current_process)
                current_process = None
            else:
                current_process.completed = True
                current_process.completion_time = time
                completed += 1
                ready_queue.remove(current_process)
                current_process = None

        # Decrement IO wait for processes waiting on IO
        for p in processes:
            if p.io_wait > 0:
                p.io_wait -= 1
                if p.io_wait == 0:
                    p.arrival = time + 1  # process will arrive next time unit after IO

        # Add processes back to ready_queue after IO
        for p in processes:
            if p.io_wait == 0 and p not in ready_queue and not p.completed and p.arrival <= time:
                ready_queue.append(p)

        # Select process with shortest remaining time
        if ready_queue:
            shortest_process = min(ready_queue, key=lambda x: x.remaining_time)
            if current_process != shortest_process:
                current_process = shortest_process

        if current_process:
            # Run the current process for 1 unit
            if current_process.start_time is None:
                current_process.start_time = time
            current_process.remaining_time -= 1
            gantt_chart.append(current_process.pid)

            # Increase waiting time for other ready processes
            for p in ready_queue:
                if p != current_process and p.remaining_time > 0 and p.io_wait == 0:
                    p.waiting_time += 1
        else:
            gantt_chart.append('idle')

        time += 1

    # Calculate turnaround time for each process
    for p in processes:
        p.turnaround_time = p.completion_time - p.arrival + p.waiting_time

    # Print results
    print("Gantt Chart:")
    print(" | ".join(str(x) for x in gantt_chart))
    print("\nProcess\tArrival\tCompletion\tTurnaround\tWaiting")
    total_tat = 0
    total_wt = 0
    for p in processes:
        print(f"P{p.pid}\t{p.arrival}\t{p.completion_time}\t\t{p.turnaround_time}\t\t{p.waiting_time}")
        total_tat += p.turnaround_time
        total_wt += p.waiting_time

    print(f"\nAverage Turnaround Time: {total_tat/n:.2f}")
    print(f"Average Waiting Time: {total_wt/n:.2f}")

# Example input
n = int(input("Enter number of processes: "))
processes = []
for i in range(n):
    arrival = int(input(f"Enter arrival time for process {i+1}: "))
    burst = int(input(f"Enter first CPU burst for process {i+1}: "))
    processes.append(Process(i+1, arrival, burst))

preemptive_sjf(processes)
