Consider the following graph 
 
The numbers written on edges represent the distance between the nodes. 
The numbers written on nodes represent the heuristic value. 
Implement A* algorithm in C/Python for above graph and find out most cost-effective path from 
A to J.

import heapq

# Graph representation
graph = {
    'A': [('B', 2), ('C', 4)],
    'B': [('D', 7), ('E', 3)],
    'C': [('F', 5)],
    'D': [('G', 1)],
    'E': [('G', 2), ('H', 6)],
    'F': [('I', 3)],
    'G': [('J', 2)],
    'H': [('J', 1)],
    'I': [('J', 7)],
    'J': []
}

# Heuristic values (h(n)) for each node (example values)
heuristic = {
    'A': 10,
    'B': 8,
    'C': 5,
    'D': 7,
    'E': 3,
    'F': 6,
    'G': 1,
    'H': 0,
    'I': 2,
    'J': 0
}

def a_star(start, goal):
    # Priority queue: stores tuples of (f_score, node, path, g_score)
    open_set = []
    heapq.heappush(open_set, (heuristic[start], start, [start], 0))
    visited = set()

    while open_set:
        f_score, current, path, g_score = heapq.heappop(open_set)

        if current == goal:
            return path, g_score

        if current in visited:
            continue
        visited.add(current)

        for neighbor, cost in graph[current]:
            if neighbor not in visited:
                g = g_score + cost
                f = g + heuristic[neighbor]
                heapq.heappush(open_set, (f, neighbor, path + [neighbor], g))

    return None, float('inf')

if __name__ == "__main__":
    start_node = 'A'
    goal_node = 'J'
    path, cost = a_star(start_node, goal_node)

    if path:
        print(f"Most cost-effective path from {start_node} to {goal_node}: {' -> '.join(path)}")
        print(f"Total cost: {cost}")
    else:
        print("No path found.")
