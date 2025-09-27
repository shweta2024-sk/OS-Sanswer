Given an initial state of a 8-puzzle problem and final state to be reached 
 
 
Find the most cost-effective path to reach the final state from initial state using A* Algorithm in 
C/Python.


import heapq

# Goal state for reference
goal_state = (1, 2, 3,
              4, 5, 6,
              7, 8, 0)

# Directions for moving blank tile: (dx, dy)
moves = {'Up': -3, 'Down': 3, 'Left': -1, 'Right': 1}

def manhattan_distance(state):
    distance = 0
    for i, val in enumerate(state):
        if val != 0:
            goal_pos = val - 1
            current_row, current_col = divmod(i, 3)
            goal_row, goal_col = divmod(goal_pos, 3)
            distance += abs(current_row - goal_row) + abs(current_col - goal_col)
    return distance

def get_neighbors(state):
    neighbors = []
    zero_index = state.index(0)

    for move, pos_change in moves.items():
        new_index = zero_index + pos_change

        # Check if move is valid:
        if move == 'Left' and zero_index % 3 == 0:
            continue
        if move == 'Right' and zero_index % 3 == 2:
            continue
        if new_index < 0 or new_index >= 9:
            continue

        # Swap zero with target tile
        new_state = list(state)
        new_state[zero_index], new_state[new_index] = new_state[new_index], new_state[zero_index]
        neighbors.append((tuple(new_state), move))
    return neighbors

def a_star(start_state):
    open_set = []
    heapq.heappush(open_set, (manhattan_distance(start_state), 0, start_state, []))  # (f, g, state, path)
    closed_set = set()

    while open_set:
        f, g, current_state, path = heapq.heappop(open_set)

        if current_state == goal_state:
            return path, g  # path to goal and cost

        if current_state in closed_set:
            continue
        closed_set.add(current_state)

        for neighbor, move in get_neighbors(current_state):
            if neighbor in closed_set:
                continue
            new_g = g + 1
            new_f = new_g + manhattan_distance(neighbor)
            heapq.heappush(open_set, (new_f, new_g, neighbor, path + [move]))

    return None, None

# Example usage:

initial_state = (1, 2, 3,
                 4, 0, 6,
                 7, 5, 8)

path, cost = a_star(initial_state)

if path is None:
    print("No solution found.")
else:
    print(f"Solution found in {cost} moves:")
    print("Moves:", " -> ".join(path))
