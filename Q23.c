 Implement AO* algorithm in C /python for following graph and find out minimum cost 
solution.
class Node:
    def __init__(self, name, children=None, cost=0, is_and_node=False):
        self.name = name
        self.children = children or []  # list of child nodes or groups of child nodes
        self.cost = cost  # heuristic or actual cost
        self.is_and_node = is_and_node  # True if AND node else OR node
        self.marked = False  # Mark node when solved
        self.solution = None  # best solution children for this node
        self.parent = None

def ao_star(node):
    print(f"Expanding Node {node.name}")

    if node.marked:
        return node.cost

    if not node.children:
        # Leaf node, cost already heuristic cost
        node.marked = True
        return node.cost

    # For OR nodes, choose minimum cost child set
    if not node.is_and_node:
        min_cost = float('inf')
        best_child = None
        for child_set in node.children:  # child_set is a list of nodes (OR means one child_set each with one node)
            cost = 0
            for child in child_set:
                child_cost = ao_star(child)
                cost += child_cost
            cost += node.cost  # add cost of node itself
            if cost < min_cost:
                min_cost = cost
                best_child = child_set
        node.cost = min_cost
        node.solution = best_child
    else:
        # For AND nodes, all children must be solved
        cost = node.cost
        for child_set in node.children:
            # In AND node, children could be sets? Usually AND node children are single nodes,
            # but let's assume children is a list of list for uniformity.
            for child in child_set:
                cost += ao_star(child)
        node.cost = cost
        node.solution = node.children

    node.marked = True
    return node.cost

def print_solution(node, level=0):
    indent = "  " * level
    print(f"{indent}Node {node.name} - Cost: {node.cost}")
    if node.solution:
        for child in node.solution:
            print_solution(child, level+1)

# Example usage:
# Construct your AND-OR graph here:

# For example:

# Leaf nodes
g = Node('G', cost=3)
h = Node('H', cost=2)
i = Node('I', cost=4)
j = Node('J', cost=1)

# Intermediate nodes - AND or OR
d = Node('D', children=[[g, h]], cost=1, is_and_node=True)  # AND node with children G and H
e = Node('E', children=[[i], [j]], cost=2, is_and_node=False)  # OR node with children I or J
b = Node('B', children=[[d]], cost=2, is_and_node=False)
c = Node('C', children=[[e]], cost=3, is_and_node=False)
a = Node('A', children=[[b], [c]], cost=1, is_and_node=False)  # Root node OR B or C

# Run AO*
total_cost = ao_star(a)

print("\nMinimum cost solution tree:")
print_solution(a)
print(f"\nTotal cost to solve {a.name}: {total_cost}")
