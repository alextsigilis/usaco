/*
ID: alextsi2
TASK: sprime
LANG: C++20
*/
#include <algorithm>
#include <array>
#include <bitset>
#include <cstdint>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <stack>
#include <vector>

constexpr uint32_t max_n = 8;

uint32_t
count_digits(uint32_t x)
{
    uint32_t n = 0;
    while(x >= 1)
    {
        x /= 10;
        ++n;
    }
    return n;
}

bool
is_prime(uint32_t x)
{
    if ( x <= 1 ) return false;
    if ( x == 2 ) return true;

    uint32_t f = 2;
    while( f <= std::ceil(std::sqrt(x)) )
    {
        if (x % f == 0)
            return false;
        f++;
    }
    return true;
}

std::vector<uint32_t>
find_sprimes(uint32_t n_digits)
{
    std::vector<uint32_t> sprimes;
    std::stack<uint32_t>  stack;

    stack.push(2);
    stack.push(3);
    stack.push(5);
    stack.push(7);

    while(! stack.empty())
    {
        uint32_t x = stack.top();
        stack.pop();
        if (count_digits(x) == n_digits)
        {
            sprimes.push_back(x);
            continue;
        }
        
        for (uint32_t d=1; d < 10; d += 2)
        {
            uint32_t y = (10 * x) + d;
            if (is_prime(y))
                stack.push(y);
        }
    }

    return sprimes;
}

int
main()
{
    uint32_t n;

    // Read input
    std::ifstream fin("sprime.in");
    fin >> n;
    fin.close(); 

    auto sprimes = find_sprimes(n);

    // Write output
    std::ofstream fout("sprime.out");
    for(auto p = sprimes.rbegin(); p != sprimes.rend(); p++)
        fout << *p << std::endl;
    fout.close();
}
