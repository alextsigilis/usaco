"""
ID: alextsin2
LANG: PYTHON3
TASK: frac1 
"""
from itertools import product
from fractions import Fraction

def frac1(n):
    xs  = product(range(0, n+1), range(1, n+1))
    ys  = filter(lambda p: p[0]<=p[1], xs)
    fs  = map(lambda p: Fraction(p[0], p[1]), ys)
    return sorted(list(set(fs)))

with open('frac1.in', 'r') as file:
    n = int(file.read().strip())

with open('frac1.out', 'w') as file:
    for f in frac1(n):
        n = f.numerator
        d = f.denominator
        file.write(f'{n}/{d}\n')
