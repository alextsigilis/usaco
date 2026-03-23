/*
ID: alextsi2
TASK: numtri 
LANG: C++20
*/
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;
constexpr size_t max_size   = 500500;
constexpr size_t size_t_max = numeric_limits<size_t>::max();
using Array = array<uint32_t, max_size>;

size_t rc2i(size_t row, size_t col)
{
    // Pre-condition col <= row
	size_t i = (row * (row + 1) / 2) + col;
    return i;
}

uint32_t get(Array& data, size_t row, size_t col)
{
    size_t i = rc2i(row, col);
    return data[i];
}

void set(Array& data, size_t row, size_t col, uint32_t val)
{
    size_t i = rc2i(row, col);
    data[i] = val;
}

void fill_row(Array& data, size_t r)
{
    if (r == 0) {
    };
    for (size_t c = 0; c <= r; ++c)
    {
        uint32_t v1 = get(data, r+1, c),
                 v2 = get(data, r+1, c+1),
                 v  = get(data, r,c) + max(v1, v2);
        set(data, r, c, v);
    }
}


void fill_max_sum(Array& data, size_t n_rows)
{
   for( size_t r = n_rows -1; r-- > 0; )
       fill_row(data, r);
}

int main()
{
    array<uint32_t, max_size> buffer;
	size_t n_rows, n_el;
	uint32_t tmp;

	ifstream fin("numtri.in");
	fin >> n_rows;
    n_el = n_rows * (n_rows + 1) / 2;
	for (size_t i=0; i < n_el; ++i)
	{
		fin >> tmp;
		buffer[i] = tmp;
	}
    fin.close();

    fill_max_sum(buffer, n_rows);
    
    ofstream fout("numtri.out");
    fout << buffer[0] << "\n";
    fout.close();

	return 0;
}
