'''
ID: alextsi2
LANG: PYTHON3
TASK : hamming
'''

import pdb
from typing import Generator
from itertools import count, takewhile

def hd(a: int, b: int) -> int:
    '''
        hd(a: int, b: int) -> int

    Hamming distance of the binary represenations of two unsigned integer `a`, `b`.
    '''
    c = a ^ b
    i, h = 0, 0
    #pdb.set_trace()
    while c > 0:
        if c & 1:
            h += 1
        c = c >> 1
    return h

def is_valid(dist: int, codewords: list[int]) -> bool:
    '''
        is_valid(dist, codewords) -> bool
   
    Checks if `codewords` a valid set of codewords, where
    very pair in `codewords` has hamming distance at least `dist`.
    '''
    n = len(codewords)
    for i in range(n):
        for j in range(i+1, n):
            if hd(codewords[i], codewords[j]) < dist:
                return False
    return True

with open('hamming.in', 'r') as f:
    N, B, D = map(int, f.readline().strip().split(' '))

limit = 2 ** B
start, codewords = 0, []
while (start < limit) and (len(codewords) < N):
    codewords = [start]
    sz, it = 1, start + 1
    while (it < limit) and (sz < N):
        ##pdb.set_trace()
        if is_valid(D, codewords + [it]):
            codewords.append(it)
            sz += 1
        it += 1
    start += 1

with open('hamming.out', 'w') as f:
    for i, x in enumerate(codewords):
        if (i+1) % 10 == 0:
            f.write(f"{x}\n")
        elif i == len(codewords) - 1:
            f.write(f"{x}\n")
        else:
            f.write(f"{x} ")
