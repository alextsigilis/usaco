"""
ID: alextsi2
TASK: milk3 
LANG: PYTHON3
"""

def search(A, B, C):
    
    def pour(state, orig, dest):
        next_state = list(state)
        free = max_cap[dest] - state[dest]

        if orig == dest: return state

        if state[dest] == max_cap[dest] or state[orig] == 0:
            pass
        elif free > state[orig]:
            next_state[dest] += state[orig]
            next_state[orig] =  0
        else:
            next_state[dest]  = max_cap[dest]
            next_state[orig] -= free
        
        return tuple(next_state)

    def nextstate(s):
        res = set()
        for i in range(3):
            for j in range(3):
                res.add(pour(s, i, j))
        return list(res - {s})

    max_cap = (A, B, C)
    state   = (0, 0, C)
    stack = [state]
    visited = set()

    while len(stack) > 0:
        s = stack.pop()
        if s in visited:
            pass
        else:
            visited.add(s)
            stack.extend(ns for ns in nextstate(s) if ns not in visited)

    return sorted(s[2] for s in visited
                  if s[0] == 0)

with open("milk3.in", "r") as fin, open("milk3.out", "w") as fout:
    A, B, C = [int(x) for x in fin.readline().split(" ")]
    res = [str(x) for x in search(A, B, C)]
    fout.write(' '.join(res) + '\n')




