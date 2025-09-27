 Write the program to simulate Non-preemptive Priority scheduling. The arrival time and first 
CPU burst and priority for different n number of processes should be input to the algorithm. 
Assume the fixed IO waiting time (2 units). The next CPU-burst should be generated randomly. 
The output should give Gantt chart, turnaround time and waiting time for each process. Also find 
the average waiting time and turnaround time..


import random

class Process:
    def __init__(self, pid, arrival, burst, priority):
        self.pid = pid
        self.arrival_time = arrival
        self.first_burst = burst
        self.priority = priority
        self.next_burst = 0
        self.io_time = 0
        self.completion_time = 0
        self.waiting_time = 0
        self.turnaround_time = 0
        self.executed_first_cpu = False
        self.remaining_burst = burst

def generate_next_burst():
    return random.randint(1, 6)

def all_processes_completed(processes):
    return all(p.completion_time > 0 for p in processes)

def simulate_priority_scheduling(processes):
    current_time = 0
    gantt_chart = []
    completed = 0
    n = len(processes)
    while completed < n:
        # Select processes that have arrived and are not completed and not in I/O
        ready_queue = [p for p in processes if p.arrival_time <= current_time and p.completion_time == 0 and p.io_time == 0]
        if not ready_queue:
            # CPU idle
            gantt_chart.append(0)
            current_time += 1
            # Reduce I/O times for processes in I/O
            for p in processes:
                if p.io_time > 0:
                    p.io_time -= 1
                    if p.io_time == 0:
                        # Update arrival time for next CPU burst after I/O
                        p.arrival_time = current_time
            continue

        # Pick process with highest priority (lowest number)
        ready_queue.sort(key=lambda x: (x.priority, x.arrival_time))
        p = ready_queue[0]

        # Calculate waiting time
        if not p.executed_first_cpu:
            p.waiting_time += current_time - p.arrival_time
        else:
            # After I/O waiting time
            wait_after_io = current_time - (p.completion_time + 2)
            if wait_after_io > 0:
                p.waiting_time += wait_after_io

        # Run process burst
        burst = p.next_burst if p.executed_first_cpu else p.first_burst

        for _ in range(burst):
            gantt_chart.append(p.pid)
            current_time += 1
            # Reduce I/O for others
            for other in processes:
                if other.io_time > 0:
                    other.io_time -= 1
                    if other.io_time == 0:
                        other.arrival_time = current_time

        p.completion_time = current_time

        if not p.executed_first_cpu:
            p.executed_first_cpu = True
            p.io_time = 2  # fixed I/O waiting
            p.next_burst = generate_next_burst()
            # Don't mark completed yet, process returns after I/O
        else:
            completed += 1

    # Calculate turnaround time
    for p in processes:
        p.turnaround_time = p.completion_time - (p.arrival_time - (2 if p.executed_first_cpu else 0))

    # Print Gantt Chart
    print("\nGantt Chart (Process IDs per time unit, 0 means CPU idle):")
    print(' | '.join(str(pid) if pid != 0 else "Idle" for pid in gantt_chart))

    # Print results
    print("\nProcess\tArrival\tPriority\tTurnaround\tWaiting")
    total_tat = 0
    total_wt = 0
    for p in processes:
        print(f"P{p.pid}\t{p.arrival_time}\t{p.priority}\t\t{p.turnaround_time}\t\t{p.waiting_time}")
        total_tat += p.turnaround_time
        total_wt += p.waiting_time

    print(f"\nAverage Turnaround Time = {total_tat / n:.2f}")
    print(f"Average Waiting Time = {total_wt / n:.2f}")

def main():
    random.seed()  # seed random number generator
    n = int(input("Enter number of processes: "))
    processes = []

    for i in range(1, n + 1):
        arrival = int(input(f"Enter arrival time for P{i}: "))
        burst = int(input(f"Enter first CPU burst for P{i}: "))
        priority = int(input(f"Enter priority for P{i} (lower number = higher priority): "))
        processes.append(Process(i, arrival, burst, priority))

    simulate_priority_scheduling(processes)

if __name__ == "__main__":
    main()
