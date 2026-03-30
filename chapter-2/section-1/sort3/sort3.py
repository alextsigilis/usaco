"""
ID: alextsin2
LANG: PYTHON3
TASK: sort3 
"""
import pdb, collections, itertools, functools

def swap(i, j):
    n_swaps = 0
    seq[i], seq[j] = seq[j], seq[i]
    n_swaps += 1
    return n_swaps

def swap_groups(v1, g1, v2, g2):
    global group, seq
    #pdb.set_trace()
    swaps = dict()
    for i in g1:
        for j in g2:
            if seq[i]==v1 and seq[j]==v2:
                if i not in swaps.keys():
                    if j not in swaps.values():
                        swaps[i] = j
    return sum(swap(i,j) for i,j in swaps.items())

with open('sort3.in', 'r') as f:
    lines = f.read().split('\n')
    length = int(lines[0])
    seq = [int(lines[i]) for i in range(1, length + 1)]

# Generate indices for each group
counts = [0 for _ in range(4)]
for e in seq:
    counts[e] += 1
cumsum = itertools.accumulate(counts)
pairs  = itertools.pairwise(cumsum)
group  = {(i+1): range(p,q)
          for i, (p,q) in enumerate(pairs)}

# Swap 2s in G1 with 1s in G2
n_swaps = swap_groups(2, group[1],
                      1, group[2])

# Swap 3s in G1 with 1s in G3
n_swaps += swap_groups(3, group[1],
                       1, group[3])

# Swap 3s in G2 with 2s in G3
n_swaps += swap_groups(3, group[2],
                       2, group[3])

# Swap 3s in G2 with 1s in G3
n_swaps += swap_groups(3, group[2],
                       1, group[3])

# Swap 1s in G2 with 2s in G1
n_swaps += swap_groups(2, group[1],
                       1, group[2])

# Swap 3s in G1 with 2s in G2
n_swaps += swap_groups(3, group[1],
                       1, group[2])

# Swap 3s in G2 with 2s in G3
n_swaps += swap_groups(3, group[2],
                       2, group[3])

with open('sort3.out', 'w') as f:
    result = n_swaps
    f.write(f'{result}\n')


# ============================================================ 
def print_seq(
        seq: list[int],
        p: tuple[int, int] = (-1, -1)
) -> None:

    i, j = p
    line0 = ' '
    line1 = '+'
    line2 = '|'
    line3 = ' '
    for idx, item in enumerate(seq):
        line0 += f' {idx}  '
        line1 += '---+'
        line2 += f' {item} |'
        if idx == i or idx == j:
            line3 += ' ^  '
        else:
            line3 += '    '
    print(line0)
    print(line1)
    print(line2)
    print(line1)
    print(line3)


