from functools import cache

N = 20

@cache
def count(x=1, s=N*(N+1)//4):
    if s == 0:
        return 1
    if x > N or s < 0:
        return 0
    c = 0
    for y in range(x + 1, N + 1):
        c += count(y, s - y)
    return c

