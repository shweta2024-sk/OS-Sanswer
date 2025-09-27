Given an initial state of a 8-puzzle problem and final state to be reached 
 
Find the most cost-effective path to reach the final state from initial state using A* Algorithm 
in C/Python. 
Consider g(n) = Depth of node and h(n) = Number of misplaced tiles. 

import heapq

class PuzzleState:
    def __init__(self, board, g, h, parent=None):
        self.board = board          # Board is a tuple of length 9 (row-wise flatten)
        self.g = g                  # Cost so far (depth)
        self.h = h                  # Heuristic cost (misplaced tiles)
        self.f = g + h              # Total cost
        self.parent = parent        # Parent node

    def __lt__(self, other):
        return self.f < other.f

def get_misplaced_tiles(current, goal):
    # Count number of tiles misplaced (excluding the blank tile 0)
    return sum(1 for i in range(9) if current[i] != 0 and current[i] != goal[i])

def get_neighbors(state):
    neighbors = []
    zero_index = state.board.index(0)

    # Possible moves for the blank (0) tile: up, down, left, right
    moves = []
    row, col = divmod(zero_index, 3)
    if row > 0: moves.append(-3)     # up
    if row < 2: moves.append(3)      # down
    if col > 0: moves.append(-1)     # left
    if col < 2: moves.append(1)      # right

    for move in moves:
        new_zero = zero_index + move
        new_board = list(state.board)
        # Swap blank with the adjacent tile
        new_board[zero_index], new_board[new_zero] = new_board[new_zero], new_board[zero_index]
        neighbors.append(tuple(new_board))

    return neighbors

def reconstruct_path(state):
    path = []
    while state:
        path.append(state.board)
        state = state.parent
    return path[::-1]

def a_star_search(initial, goal):
    h = get_misplaced_tiles(initial, goal)
    start_state = PuzzleState(initial, g=0, h=h)
    
    open_list = []
    heapq.heappush(open_list, start_state)

    closed_set = set()

    while open_list:
        current_state = heapq.heappop(open_list)

        if current_state.board == goal:
            return reconstruct_path(current_state)

        closed_set.add(current_state.board)

        for neighbor in get_neighbors(current_state):
            if neighbor in closed_set:
                continue

            g = current_state.g + 1
            h = get_misplaced_tiles(neighbor, goal)
            neighbor_state = PuzzleState(neighbor, g, h, current_state)

            # Check if neighbor with lower f already in open_list
            # For simplicity, add it anyway; ideally use better data structure
            heapq.heappush(open_list, neighbor_state)

    return None

def print_board(board):
    for i in range(0, 9, 3):
        print(board[i:i+3])
    print()

if __name__ == "__main__":
    # Define initial and goal states as tuples
    initial = (1, 2, 3,
               4, 0, 6,
               7, 5, 8)

    goal = (1, 2, 3,
            4, 5, 6,
            7, 8, 0)

    path = a_star_search(initial, goal)

    if path:
        print(f"Solution found in {len(path)-1} moves.\n")
        for step, state in enumerate(path):
            print(f"Step {step}:")
            print_board(state)
    else:
        print("No solution found.")
