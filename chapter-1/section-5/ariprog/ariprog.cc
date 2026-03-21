/*
ID: alextsi2
TASK: ariprog 
LANG: C++14
*/
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
#include <utility>

using namespace std;

constexpr uint32_t num_bisquares(uint32_t max_val)
{
    return (max_val + 1) * (max_val + 2) / 2;
}

constexpr uint32_t M = 250;
constexpr uint32_t MAX_NUM = 2*M*M + 1;

array<bool, MAX_NUM> LUT;

bool isbisquare(uint32_t x)
{
    if (x >= MAX_NUM) return false;
    return LUT[x];
}

uint32_t bisquare_generator()
{
    static uint32_t p = 0,
                    q = 0;
    uint32_t bisquare = p*p + q*q;
    switch (q < p)
    {
        case true:  ++q;
                    break;
        case false: p++;
                    q = 0;
    }
    LUT[bisquare] = true;
    return bisquare;
}

bool isvalid(uint32_t init, uint32_t diff, uint32_t length)
{

    uint32_t term = init + diff + diff,
             sz = 2;
    while ((sz < length) && isbisquare(term))
    {
        term += diff;
        sz++;
    }
    return sz == length ? true : false;
}


vector<pair<uint32_t, uint32_t>>
findvalid(
        vector<uint32_t>::const_iterator start,
        vector<uint32_t>::const_iterator stop, 
        uint32_t length)
{

    using Result = vector<pair<uint32_t,uint32_t>>;

    Result r;
    for (auto a0 = start; a0 != stop; ++a0)
        for(auto a1 = next(a0); a1 != stop; ++a1)
        {
            uint32_t init = *a0,
                     diff = (*a1) - (*a0);
            if (isvalid(init, diff, length))
            {
                r.push_back(make_pair(init, diff));
            }
        }
    return r;
}
                    


int main()
{

    // Read input
    //
    uint32_t n = 0, m = 0;
    ifstream fin("ariprog.in");
    fin >> n >> m;
    fin.close();

    // Allocate space for porblem
    //
    uint32_t                        sz = num_bisquares(m);
    vector<uint32_t>                bisquares(sz, 0);
    vector<pair<uint32_t,uint32_t>> result;

    // Solve the problem
    //
    generate(
        bisquares.begin(),
        bisquares.end(),
        bisquare_generator
    );
    sort(
        bisquares.begin(),
        bisquares.end()
    );
    
    auto end = unique(
        bisquares.begin(),
        bisquares.end()
    );

    result = findvalid(
        bisquares.begin(),
        end,
        n
    );

    sort(
        result.begin(),
        result.end(),
        [](auto x, auto y){ return x.first < y.first; }
    );
    stable_sort(
        result.begin(),
        result.end(),
        [](auto x, auto y){ return x.second < y.second; }
    );

    // Write output
    //
    ofstream fout("ariprog.out");
    switch (result.size())
    {
        case 0:  fout << "NONE" << endl;
                 break;
        default: for (auto p : result)
                     fout << p.first << " " << p.second << endl;
                 break;
    }
    fout.close();
    return 0;
}
