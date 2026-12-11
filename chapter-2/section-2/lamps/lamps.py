"""
ID: alextsi2
LANG: PYTHON3
TASK: lamps
"""
import itertools

def press_once(state: tuple[int], b: int) -> tuple[int]:
    match b:
        case 0: pred = lambda k: True
        case 1: pred = lambda k: k % 2 == 1
        case 2: pred = lambda k: k % 2 == 0
        case 3: pred = lambda k: k % 3 == 1
        case _: raise ValueError("Unknown button")
    return tuple(s ^ 1 if pred(k+1) else s
                 for k,s in enumerate(state))

def press(state: tuple[int], xs: tuple[int]) -> tuple[int]:
    for b, x in enumerate(xs):
        if x == 1:
            state = press_once(state, b)
    return state

def i0(x: tuple[int]) -> set[int]:
    return set(i+1 for i,b in enumerate(x)
                 if b == 0)

def i1(x: tuple[int]) -> set[int]:
    return set(i+1 for i,b in enumerate(x)
                 if b == 1)

# Read input
with open('lamps.in', 'r') as f:
    lines = f.readlines()
    N = int(lines[0].strip())
    C = int(lines[1].strip())
    on = set(map(int, lines[2].split()[:-1]))
    off = set(map(int, lines[3].split()[:-1]))

initial_state = tuple(1 for _ in range(N))
combinations = filter(lambda x: sum(x) <= C and sum(x) % 2 == C % 2,
                      itertools.product(range(2), repeat=4))
states = map(lambda bin: press(initial_state, bin),
                    combinations)
# Apply the constraint of the on and off lamps
final_states = filter(lambda s: on <= i1(s) and off <= i0(s),
                      states)
solution = sorted(final_states,
                  key=lambda s: sum(b * (2 ** k) for k,b in enumerate(reversed(s))))
# Write output
with open('lamps.out', 'w') as f:
    if solution == []:
        f.write('IMPOSSIBLE\n')
    else:
        for s in solution:
            for b in s:
                f.write(str(b))
            f.write('\n')
print('DONE.')
