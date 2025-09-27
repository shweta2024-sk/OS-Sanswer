Consider the following graph 
 
The numbers written on edges represent the distance between the nodes. 
The numbers written on nodes represent the heuristic value. 
Implement A* algorithm in C/Python for above graph and find out most cost-effective path 
from A to J. 

import heapq

# Graph nodes with edges: {node: [(neighbor, cost), ...]}
graph = {
    'A': [('B', 4), ('C', 3)],
    'B': [('D', 5), ('E', 12)],
    'C': [('F', 7)],
    'D': [('G', 3)],
    'E': [('G', 7), ('H', 6)],
    'F': [('H', 3)],
    'G': [('I', 2)],
    'H': [('I', 2), ('J', 8)],
    'I': [('J', 2)],
    'J': []
}

# Heuristic values h(n) for nodes
heuristic = {
    'A': 10,
    'B': 8,
    'C': 7,
    'D': 6,
    'E': 4,
    'F': 5,
    'G': 2,
    'H': 4,
    'I': 1,
    'J': 0
}

def a_star(start, goal):
    # Priority queue: stores tuples (f_score, node)
    open_set = []
    heapq.heappush(open_set, (heuristic[start], start))

    # For path reconstruction
    came_from = {}

    # Cost from start to node
    g_score = {node: float('inf') for node in graph}
    g_score[start] = 0

    while open_set:
        current_f, current = heapq.heappop(open_set)

        if current == goal:
            # Reconstruct path
            path = []
            while current in came_from:
                path.append(current)
                current = came_from[current]
            path.append(start)
            path.reverse()
            return path, g_score[goal]

        for neighbor, cost in graph[current]:
            tentative_g = g_score[current] + cost
            if tentative_g < g_score[neighbor]:
                came_from[neighbor] = current
                g_score[neighbor] = tentative_g
                f_score = tentative_g + heuristic[neighbor]
                heapq.heappush(open_set, (f_score, neighbor))

    return None, float('inf')

path, cost = a_star('A', 'J')
if path:
    print(f"Most cost-effective path from A to J: {' -> '.join(path)}")
    print(f"Total cost: {cost}")
else:
    print("No path found from A to J")
