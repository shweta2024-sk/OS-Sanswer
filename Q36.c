 Write the simulation program using FCFS. The arrival time and first CPU bursts of different 
jobs should be input to the system. Assume the fixed I/O waiting time (2 units). The next CPU burst 
should be generated using random  function. The output  should give the Gantt  chart, 
Turnaround     Time     and     Waiting      time      for      each      process      and      average times.
import random

def fcfs_scheduling(n, processes, io_wait=2):
    # Each process: [arrival_time, first_cpu_burst, second_cpu_burst, completion_time, waiting_time, turnaround_time]
    
    # Generate second CPU burst randomly (1 to 10)
    for p in processes:
        p.append(random.randint(1, 10))
    
    # Sort processes by arrival time (FCFS)
    processes.sort(key=lambda x: x[0])
    
    current_time = 0
    gantt_chart = []
    
    for i, p in enumerate(processes):
        arrival, cpu1, cpu2 = p[0], p[1], p[2]
        
        # Wait if process arrives after current time
        if current_time < arrival:
            gantt_chart.append(('Idle', current_time, arrival))
            current_time = arrival
        
        # First CPU burst
        start1 = current_time
        end1 = start1 + cpu1
        gantt_chart.append((f'P{i+1}', start1, end1))
        current_time = end1
        
        # I/O waiting time (process off CPU)
        current_time += io_wait
        
        # Second CPU burst
        start2 = current_time
        end2 = start2 + cpu2
        gantt_chart.append((f'P{i+1}', start2, end2))
        current_time = end2
        
        # Completion time
        p.append(current_time)
    
    # Calculate waiting and turnaround times
    total_wt = 0
    total_tt = 0
    print("\nProcess\tArrival\tCPU1\tCPU2\tCompletion\tWaiting\tTurnaround")
    for i, p in enumerate(processes):
        arrival, cpu1, cpu2, completion = p[0], p[1], p[2], p[3]
        turnaround = completion - arrival
        waiting = turnaround - (cpu1 + cpu2 + io_wait)
        total_wt += waiting
        total_tt += turnaround
        
        print(f"P{i+1}\t{arrival}\t{cpu1}\t{cpu2}\t{completion}\t\t{waiting}\t{turnaround}")
    
    avg_wt = total_wt / n
    avg_tt = total_tt / n
    
    # Print Gantt Chart
    print("\nGantt Chart:")
    for task, start, end in gantt_chart:
        print(f"| {task} [{start} - {end}] ", end="")
    print("|")
    
    print(f"\nAverage Waiting Time: {avg_wt:.2f}")
    print(f"Average Turnaround Time: {avg_tt:.2f}")

# Input from user
n = int(input("Enter number of processes: "))
processes = []
for i in range(n):
    at = int(input(f"Arrival time of process {i+1}: "))
    cpu1 = int(input(f"First CPU burst of process {i+1}: "))
    processes.append([at, cpu1])

fcfs_scheduling(n, processes)
