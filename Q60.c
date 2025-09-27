 
Write the simulation program using FCFS. The arrival time and first CPU bursts of different jobs 
should be input to the system. Assume the fixed I/O waiting time (2 units). The next CPU burst 
should be generated using random function. The output should give the Gantt chart, Turnaround 
Time and Waiting time for each process and average times.

import random

def fcfs_scheduling(processes, arrival_times, first_bursts, io_wait=2, max_bursts=3):
    n = len(processes)
    # For each process, generate a list of CPU bursts (first one input, others random)
    cpu_bursts = []
    for i in range(n):
        bursts = [first_bursts[i]]
        for _ in range(max_bursts - 1):
            bursts.append(random.randint(1, 10))  # Random burst between 1 and 10 units
        cpu_bursts.append(bursts)
    
    # Variables to track completion times, waiting times, etc.
    completion_times = [0] * n
    waiting_times = [0] * n
    turnaround_times = [0] * n
    
    time = 0  # Current time
    gantt_chart = []
    
    # Sort processes by arrival time
    proc_order = sorted(range(n), key=lambda x: arrival_times[x])
    
    for p in proc_order:
        # If process arrives after current time, advance time
        if arrival_times[p] > time:
            time = arrival_times[p]
        
        total_burst = 0
        for i, burst in enumerate(cpu_bursts[p]):
            # CPU burst
            gantt_chart.append((time, p, 'CPU'))
            time += burst
            total_burst += burst
            
            # I/O wait except after last burst
            if i < len(cpu_bursts[p]) - 1:
                gantt_chart.append((time, p, 'IO'))
                time += io_wait
        
        completion_times[p] = time
        turnaround_times[p] = completion_times[p] - arrival_times[p]
        waiting_times[p] = turnaround_times[p] - total_burst - io_wait * (len(cpu_bursts[p]) - 1)
    
    # Print Gantt Chart
    print("\nGantt Chart:")
    for t, p, phase in gantt_chart:
        print(f"Time {t}: Process {processes[p]} {phase}")
    
    # Print times for each process
    print("\nProcess\tArrival\tCompletion\tTurnaround\tWaiting")
    for i in range(n):
        print(f"{processes[i]}\t{arrival_times[i]}\t{completion_times[i]}\t\t{turnaround_times[i]}\t\t{waiting_times[i]}")
    
    avg_tat = sum(turnaround_times) / n
    avg_wt = sum(waiting_times) / n
    print(f"\nAverage Turnaround Time: {avg_tat:.2f}")
    print(f"Average Waiting Time: {avg_wt:.2f}")

# Example usage
n = int(input("Enter number of processes: "))
processes = list(range(1, n+1))
arrival_times = []
first_bursts = []

for i in range(n):
    at = int(input(f"Enter arrival time of process {i+1}: "))
    bt = int(input(f"Enter first CPU burst of process {i+1}: "))
    arrival_times.append(at)
    first_bursts.append(bt)

fcfs_scheduling(processes, arrival_times, first_bursts)
