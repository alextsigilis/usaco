"""
ID: alextsin2
LANG: PYTHON3
TASK: castle 
"""
import pdb
from dataclasses import dataclass
from itertools import product, chain, takewhile

# Read input

with open('castle.in', 'r') as f:
    n_cols, n_rows = map(int, f.readline().strip().split())
    descr_nums = []
    for i in range(n_rows):
        descr_nums.extend(map(int, f.readline().strip().split()))

# Define constants

sz  = n_cols * n_rows

row = [(i // n_cols) for i in range(sz)]
col = [(i % n_cols) for i in range(sz)]

VALUE = {'W': 0b0001,
         'N': 0b0010,
         'E': 0b0100,
         'S': 0b1000}

# Define helper functions

def has_wall(i, dir):
    return bool(descr_nums[i] & VALUE[dir])

def index(r, c):
    if (r < 0) or (r >= n_rows) or (c < 0) or (c >= n_cols):
        return None
    return (r * n_cols) + c

def grid_neighbors(i):
    r = row[i]
    c = col[i]
    ns = {'W': index(r, c-1),
          'N': index(r-1, c),
          'E': index(r, c+1),
          'S': index(r+1, c)}
    return {d:j for d,j in ns.items() if j != None}

def conn_neighbors(i):
    gns = grid_neighbors(i)
    return {d:j for d,j in gns.items()
            if not has_wall(i,d)}

neighbors = [conn_neighbors(i) for i in range(sz)]

# Find rooms

rooms = []
room_of = [-1 for _ in range(sz)]

stack = [i for i in range(sz)]
while stack:
    i = stack.pop()
    if room_of[i] == -1:
        rooms.append([i])
        room_of[i] = len(rooms)-1
    for j in neighbors[i].values():
        if room_of[j] == -1:
            room_of[j] = len(rooms)-1;
            rooms[-1].append(j)
            stack.append(j)

# Largest room

room_sz = [len(r) for r in rooms]

lr = max(range(len(rooms)), key=lambda i: room_sz[i])

# Map : Module idx => Room idx

room_of = [None for _ in range(sz)]
for i in range(sz):
    for r, room in enumerate(rooms):
        if i in room:
            room_of[i] = r

# List of modules neighboring the largest room.

modules_of = [[] for _ in rooms]
for ri, room in enumerate(rooms):
    for i in room:
        for d,j in grid_neighbors(i).items():
            if has_wall(i,d) and room_of[i] != room_of[j]:
                modules_of[ri].append(
                        {
                            'dir': d,
                            'idx': j,
                            'row': row[j],
                            'col': col[j],
                            'rsz': room_sz[room_of[j]]
                        })
    # Sort based on 'rsz'
    modules_of[ri].sort(key=lambda m: m['rsz'],
                        reverse=True)
    # Keep only the top ones
    modules_of[ri] = {
            'sz'     : room_sz[ri],
            'module' : [m for m in modules_of[ri]
                        if m['rsz'] == modules_of[ri][0]['rsz']]
    }

# Find max merged rooms size
M = max([ms['sz'] + ms['module'][0]['rsz'] for ms in modules_of])


modules = chain.from_iterable(ms['module'] for ms in modules_of
                              if (ms['sz'] + ms['module'][0]['rsz']) == M)
modules = list(modules)

def wall_to_remove(m):
    match m['dir']:
        case 'W':
            r = m['row']
            c = m['col']
            d = 'E'
        case 'N':
            r = m['row']+1
            c = m['col']
            d = 'N'
        case 'E':
            r = m['row']
            c = m['col']-1
            d = 'E'
        case 'S':
            r = m['row']
            c = m['col']
            d = 'N'
    return f"{r+1} {c+1} {d}"


if len(modules) > 1:
    # Sort West -> East
    modules.sort(key=lambda m: m['col'])

    if modules[0]['col'] == modules[1]['col']: # If Tie
        modules = [m for m in modules if m['col'] == modules[0]['col']]
        # Sort South -> North
        modules.sort(key=lambda m: m['row'], reverse=True)
        # NS before WE
        modules.sort(key=lambda m: 0 if m['dir'] in ['N','S'] else 1)


w = wall_to_remove(modules[0])

with open('castle.out', 'w') as f:
    f.write(f'{len(rooms)}\n')
    f.write(f'{room_sz[lr]}\n')
    f.write(f'{M}\n')
    f.write(f'{w}\n')

