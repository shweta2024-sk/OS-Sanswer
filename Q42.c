 
Write the simulation program using SJF(non-preemptive). The arrival time and first CPU bursts of 
different jobs should be input to the system. The Assume the fixed I/O waiting time (2 units).The next 
CPU burst should be generated using random function. The output should give the Gantt chart,    
Turnaround    Time    and    Waiting    time    for    each    process     and     average times.


import random

def sjf_non_preemptive(processes, io_wait=2):
    n = len(processes)
    completed = [False] * n
    burst_times = [p['cpu_bursts'][:] for p in processes]  # deep copy CPU bursts list
    arrival_times = [p['arrival'] for p in processes]
    current_time = 0
    gantt_chart = []
    waiting_time = [0] * n
    turnaround_time = [0] * n

    # To handle multiple CPU bursts per process (simulate I/O wait)
    # For simplicity, simulate only 2 CPU bursts per process here
    cpu_bursts_remaining = [len(burst_times[i]) for i in range(n)]

    while not all(completed):
        # Find processes that have arrived and still have bursts
        available = []
        for i in range(n):
            if not completed[i] and arrival_times[i] <= current_time and cpu_bursts_remaining[i] > 0:
                available.append(i)

        if not available:
            # If no process is available, advance time
            current_time += 1
            continue

        # Find process with shortest next CPU burst
        shortest_process = min(available, key=lambda x: burst_times[x][len(burst_times[x]) - cpu_bursts_remaining[x]])
        burst_index = len(burst_times[shortest_process]) - cpu_bursts_remaining[shortest_process]
        burst = burst_times[shortest_process][burst_index]

        # Run this CPU burst
        gantt_chart.append((shortest_process, current_time, current_time + burst))
        current_time += burst
        cpu_bursts_remaining[shortest_process] -= 1

        # Simulate I/O wait time if more CPU bursts remain
        if cpu_bursts_remaining[shortest_process] > 0:
            current_time += io_wait
            arrival_times[shortest_process] = current_time  # process arrives back after I/O

        else:
            # Process completed
            completed[shortest_process] = True
            turnaround_time[shortest_process] = current_time - processes[shortest_process]['arrival']
            total_cpu_time = sum(burst_times[shortest_process])
            waiting_time[shortest_process] = turnaround_time[shortest_process] - total_cpu_time - io_wait * (len(burst_times[shortest_process]) - 1)

    # Print Gantt chart
    print("Gantt Chart:")
    for p, start, end in gantt_chart:
        print(f"P{p+1} [{start} - {end}]", end=" | ")
    print("\n")

    # Print turnaround and waiting times
    print("Process\tTurnaround Time\tWaiting Time")
    for i in range(n):
        print(f"P{i+1}\t{turnaround_time[i]}\t\t{waiting_time[i]}")

    avg_turnaround = sum(turnaround_time) / n
    avg_waiting = sum(waiting_time) / n

    print(f"\nAverage Turnaround Time: {avg_turnaround:.2f}")
    print(f"Average Waiting Time: {avg_waiting:.2f}")

# Example usage:

n = int(input("Enter number of processes: "))
processes = []

for i in range(n):
    arrival = int(input(f"Arrival time for P{i+1}: "))
    first_burst = int(input(f"First CPU burst for P{i+1}: "))

    # Generate second CPU burst randomly between 1 and 10 (for demonstration)
    second_burst = random.randint(1, 10)

    processes.append({
        'arrival': arrival,
        'cpu_bursts': [first_burst, second_burst]
    })

sjf_non_preemptive(processes)
