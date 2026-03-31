'''
ID: joh
LANG: PYTHON3
TASK : holstein
'''
def add(s1: list[int], s2: list[int]) -> list[int]:
    return [x+y for x,y in zip(s1, s2)]

with open('holstein.in', 'r') as f:
    V = int(f.readline())
    req = tuple(int(s.strip()) for s in f.readline().strip().split(' '))
    G = int(f.readline())
    scoups = []
    for g in range(G):
        scoups.append(tuple(int(s.strip()) for s in f.readline().strip().split(' ')))

options = [op for op in range(2 ** G)]

def digit(opt: int, i: int) -> int:
    return (1 << i) & opt

def choose(opt: int) -> list[int]:
    res = [0 for _ in range(V)]
    for i in range(G):
        if digit(opt, i):
            res = add(res, scoups[i])
    return res

def is_valid(opt: int) -> bool:
    s = choose(opt)
    for x,y in zip(s, req):
        if x < y:
            return False
    return True

valid_opt = [op for op in options if is_valid(op)]
valid_opt.sort()

def value(opt: int):
    r = 0
    for i in range(G):
        if digit(opt, i):
            r += 1
    return r

with open('holstein.out', 'w') as f:
    valid_opt.sort(key=value)
    opt = valid_opt[0]
    answer = [value(opt)]
    i, x = 0, opt
    while x > 0:
        if digit(opt, i):
            answer.append(i+1)
        x = x >> 1
        i += 1
    f.write(' '.join(map(str,answer)))
