/*
ID: alextsi2
TASK: skidesign 
LANG: C++14
*/
#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <algorithm>
#include <limits>

/* This is an interesting problem. 
 *
 * In any valid solution the difference between the highest and lowest hill will be at most 17.
 *
 * Let [L, L + 17] the minimizing interval.
 *
 * The cost of transforming` the original hills in order to lie in the interval is calculated 
 * by function `interval_cost`.
 *
 * To find the minimizing interval we search all of them
 *  [low, low + 17] -> [low + 1, low + 18] ... -> [high - 17, high]
 * and pick the one with the minimum cost
 */

constexpr uint32_t MAX_DIFF = 17;

int32_t square(uint32_t x)
{
    return x * x;
}

uint32_t cost(uint32_t l, uint32_t h, uint32_t e)
{
    if (e < l) return square(l - e);
    if (e > h) return square(h - e);
    return 0;
}

uint32_t interval_cost(uint32_t l, uint32_t h,
                       std::vector<uint32_t>::iterator b,
                       std::vector<uint32_t>::iterator e)
{
    uint32_t ic = 0;
    for (auto current = b; current != e; current++)
    {
        ic += cost(l, h, *current);
    }

    return ic;
}

uint32_t min_cost(std::vector<uint32_t>::iterator b,
                  std::vector<uint32_t>::iterator e,
                  uint32_t max_diff = MAX_DIFF)
{
    uint32_t low  = *std::min_element(b, e),
             high = *std::max_element(b, e),
             result = std::numeric_limits<uint32_t>::max();

    for (auto c = low; c + max_diff <= high; c++)
    {
        uint32_t tmp = interval_cost(c, c + max_diff, b, e);
        result = (tmp < result) ? tmp : result;
    }

    return result;
}

int main()
{
    /* Define variables */

    uint32_t N;
    std::ifstream fin("skidesign.in");
    std::ofstream fout("skidesign.out");
    std::vector<uint32_t> elevations;
    
    /* Read input data */
    
    fin >> N;
	for (int i = 0; i < N; i++)
	{
        int tmp; fin >> tmp;
        elevations.push_back(tmp);
	}

    /* Calculate minimum cost */

    auto result = min_cost(elevations.begin(), elevations.end());

    /* Write out result */
    std::cout << result;
    fout << result << std::endl;
    return 0;
}
