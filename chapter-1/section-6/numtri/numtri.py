"""
ID: alextsi2
TASK: numtri 
LANG: PYTHON3
"""
from functools import cache

def nextpos(r, c):
    if r == len(rows):
        return []
    return [(r+1, c),
            (r+1, c+1)]

def maxsum(r, c):
    # Pre-condition: r < n_rows ^ c <= 1
    if r == len(rows):
        return 0
    if lut[r][c]:
        return lut[r][c]
    lut[r][c] = rows[r][c] + max([maxsum(i,j)
                                  for i,j in nextpos(r,c)],
                                 default=0)
    return lut[r][c]

    return 
if __name__ == '__main__':

    with open('numtri.in','r') as fi, open('numtri.out','w') as fo:
        # read input
        lines = [l.strip() for l in fi.readlines()]
        # parse input
        n_rows = int(lines[0])
        rows = [[int(s) for s in l.split(' ')] for l in lines[1:]]
        # Generate Look-Up-Table
        lut = [[None for _ in row] for row in rows]
        for c in range(n_rows):
            lut[-1][c] = rows[-1][c]
        # Calculate max sum
        res = maxsum(0,0)
        # Write output
        fo.write(f'{res}\n')
