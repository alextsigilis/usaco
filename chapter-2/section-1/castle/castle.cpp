#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <utility>

/*
 *  Definitions
 */

enum Direction
{
    west  = 0,
    north = 1,
    east  = 2,
    south = 8
};

constexpr uint16_t                   MAX_ROWS   = 50;
constexpr uint16_t                   MAX_COLS   = 50;
constexpr uint16_t                   MAX_SIZE   = MAX_ROWS * MAX_COLS;
constexpr std::array<Direction, 4> DIRECTIONS = {west, north, east, south};

using Array = std::array<uint16_t, MAX_SIZE>;

/*
 *  Dimentions & Indexes.
 */

struct Dims
{
    uint16_t rows;
    uint16_t cols;
};

uint16_t
size (Dims d)
{
    return d.rows * d.cols;
}

uint16_t
index (uint16_t r, uint16_t c, Dims d)
{
    return (r * d.rows) + c;
}

uint16_t
row (uint16_t idx, Dims d)
{
    return idx / d.cols;
}

uint16_t
col (uint16_t idx, Dims d)
{
    return idx % d.cols;
}

uint16_t
neighbor (uint16_t idx, Dims dims, Direction dir)
{
    // Pre-condition: idx < size(dims)
    uint16_t r = row(idx, dims),
             c = col(idx, dims),
           /* Maximum allowed values for r and c. */
           R = dims.rows - 1,
           C = dims.cols - 1;

    switch (dir)
    {
        case west:  return (c != 0) ? index(r, c - 1, dims)
                                    : idx;
        case north: return (r != 0) ? index(r - 1, c, dims)
                                    : idx;
        case east:  return (c != C) ? index(r, c + 1, dims)
                                    : idx;
        case south: return (r != R) ? index(r + 1, c, dims)
                                    : idx;
    }
}

/*
 *  I/O
 */

Dims
read(Array& input)
{
    uint16_t        i{0};
    Dims          dims{0,0};
    std::ifstream input_file("castle.in");


    input_file >> dims.cols >> dims.rows;
    while (i < size(dims))
    {
        input_file >> input[i++];
    }
    input_file.close();
    return dims;
}

/*
 * Computations
 */

Array::iterator
stack_init(Array& stack, Dims  d)
{
    // Pre-condition: size(d) <= MAX_SIZE.
    uint16_t i  = 0;
    uint16_t sz = size(d);

    for(uint16_t i=0; i!=sz; ++i)
        stack[i] = i;
    return stack.begin() + sz;
}

bool
not_empty(Array& stack, Array::iterator sp)
{
    // Pre-condition: sp = stack.begin() + k, for some k>=0.
    return sp != stack.begin();
}

bool
has_room(Array& rooms, uint16_t m)
{
    // Pre-condition: rooms is initialized with 0.
    return rooms[m] == 0 ? false : true;
}

bool
has_wall(Array nums, uint16_t m, Direction d)
{
    /*
     * Getting wall configurations
     * ---------------------------- 
     *      WEST  =  0 0 0 1
     *      NORTH =  0 0 1 0
     *      NORTH =  0 1 0 0
     *      SOUTH =  1 0 0 0
     *
     * So if descr_num(i,j) = 1 0 1 1 and we want to check if has
     * was wall to the WEST = 0 0 0 1
     * we can *ADD* them     -------- 
     *                        0 0 0 1
    */
    return nums[m] & static_cast<uint16_t>(d);
}


void
push_neighbors(Array::iterator& sp,
               Array&           nums,
               Array&           rooms,
               uint16_t         m,
               Dims             dims,
               uint16_t         room)
{
    for (auto dir : DIRECTIONS)
    {
        uint16_t n = neighbor(m, dims, dir);
        if ((! has_room(rooms, n)) && (! has_wall(nums, m, dir)))
        {
            rooms[n] = room;
            *(sp++)  = n;
        }
    }
    // Post-condition: Every room pushed to the stack has an assigned room.
}

uint16_t
fill_rooms(Array& nums, Array& rooms, Dims dims)
{
    Array stack;
    auto  sp = stack_init(stack, dims); 
    uint16_t n_rooms = 0;

    while (not_empty(stack, sp))
    {
        uint16_t m = *(--sp);
        if (! has_room(rooms, m))
            rooms[m] = ++n_rooms;
        push_neighbors(sp, nums, rooms, m, dims, n_rooms);
    }
                            
    return n_rooms;
}

int
main()
{
    Array input,
          rooms;
    Dims d = read(input);

    
    std::cout << fill_rooms(input, rooms, d) << "\n";

    return 0;
}

