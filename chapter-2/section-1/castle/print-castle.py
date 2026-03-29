import pdb

with open('castle.in', 'r') as f:
    n_cols, n_rows = map(int, f.readline().strip().split())
    descr_nums = []
    for i in range(n_rows):
        descr_nums.extend(map(int, f.readline().strip().split()))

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


# Print column numbers
print('  ', end='')
for i in range(n_cols):
    print(f'   {i:02d}', end='')
print()

# Print north wall
print('   ', end='')
for i in range(n_cols):
    print(f'#####', end='')
print('#')

def print_row(r):
    #pdb.set_trace()
    line0 = f'{r:02d} #'
    line1 =  '   #'
    for c in range(n_cols):
        line0 += '    '
        if has_wall(index(r,c), 'E'):
            line0 += '#'
        else:
            line0 += '|'
        if has_wall(index(r,c), 'S'):
            line1 += '#####'
        else:
            line1 += '----#'
    print(line0)
    print(line1)


for r in range(n_rows):
    print_row(r)

