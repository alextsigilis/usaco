#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>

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

enum Directions
{
    WEST,
    NORTH,
    EAST,
    SOUTH
};

constexpr std::array<Directions, 4> directions = {WEST, NORTH, EAST, SOUTH};
constexpr size_t                    max_size   = 50 * 50;


bool
has_wall(unsigned int x, Directions d)
{
    unsigned int y;
    switch (d)
    {
        case WEST:  y = 0b0001;
                    break;
        case NORTH: y = 0b0010;
                    break;
        case EAST:  y = 0b0100;
                    break;
        default:    y = 0b1000;
      /* SOUTH */   break;
    }
    return static_cast<bool>(y & x);
}

size_t
row(size_t idx, size_t cols)
{
    return idx / cols;
}

size_t
column(size_t idx, size_t cols)
{
    return idx % cols;
}

size_t
rc2idx(size_t r, size_t c, size_t cols)
{
    return (r * cols) + c;
}

size_t
neighbor(size_t idx , Directions d, size_t rows, size_t cols)
{

    // Pre-condition: idx < rows * cols
    size_t r = row(idx, cols),
           c = column(idx, cols);

    switch (d)
    {
        case WEST:
            if (c == 0)     return idx;
            return          rc2idx(r, c-1, cols);
        case NORTH:
            if (r == 0)     return idx;
            return          rc2idx(r-1, c, cols);
        case EAST:
            if (c == cols-1) return idx;
            return           rc2idx(r, c+1, cols);
        case SOUTH:
            if (r == rows-1) return idx;
            return           rc2idx(r+1, c, cols);
        default:
            return          idx;
    }
    // Post-condition: If there is no neighbor `idx` is returned.
}

int
find_rooms(uint16_t *input,  /* Pointer to input array.  */
           size_t    rows,   /* rows of array.           */
           size_t    cols,   /* columns of array.        */
           uint16_t *output  /* Pointer to output array. */)
{
    size_t   sz      = rows * cols;
    uint16_t n_rooms = 0;
    // Pre-condition: outputs are initialized to 0.

    for(size_t i=0; i<sz; ++i)
    {
        if (output[i]) continue;
        for(Directions d : directions)
        {
            size_t k = neighbor(i, d, rows, cols);
            if (output[k] && (k != i) && (! has_wall(input[i], d)))
            {
                output[i] = output[k];
                break;
            }
        }
        if (! output[i]) output[i] = ++n_rooms;
    }
    std::sort(output, output + sz);
    return 0;
}

int
main()
{

    size_t   columns, rows;
    uint16_t descr_nums[max_size];
    uint16_t rooms[max_size] = {0};

    /* Read input */
    std::ifstream fin("castle.in");
    fin >> columns >> rows;
    for(size_t r=0; r<rows; ++r)
        for(size_t c=0; c<columns; ++c)
        {
            uint16_t tmp;
            size_t   i = rc2idx(r,c, columns);
            fin >> tmp;
            descr_nums[i] = tmp;
        }
    fin.close();

    size_t n_elem = columns * rows;
    find_rooms(descr_nums, rows, columns, rooms);

    for(size_t r=0; r<rows; ++r)
        for(size_t c=0; c<columns; ++c)
        {
            auto i = rc2idx(r,c,columns);
            std::cout << r << ", " << c << ": " << rooms[i] << std::endl;
        }
    
    return 0;
}
