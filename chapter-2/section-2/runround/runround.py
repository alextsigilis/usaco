from itertools import cycle, islice

digits = 41 * [-1]

with open("runround.in", "r") as f:
    data = f.read()
    num = int(data)
    digits = list(map(int, data))
    
def is_runround(digits: list[int]) -> bool:
    L = len(digits)
    seen = [0 for _ in range(10)]
    i = d = 0
    while i < L:
        seen[digits[d]] += 1
        d = (d + digits[d]) % L
        i += 1
    for s in seen:
        if s > 1: return False
    return True

        

