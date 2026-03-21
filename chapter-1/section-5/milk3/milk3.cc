#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <stack>
#include <vector>

using namespace std;

enum Bucket
{
    A = 0,
    B = 1,
    C = 2,
};

constexpr array<Bucket,3> BUCKETS = {A, B, C};

struct State
{
    inline static array<int,3> max_cap = {1, 2, 3};
    array<int,3> cap;

    bool operator== (const State& other)
    {
        return cap == other.cap;
    }

    State pour(Bucket f, Bucket t)
    {
        State nxt(cap);

        if (f == t)               return *this;
        if (cap[t] == max_cap[t]) return *this;

        int free = max_cap[t] - cap[t];

        if (free > cap[f]) {
            nxt.cap[f] = 0;
            nxt.cap[t]  += cap[f];
        } else {// free < cap[f]
            nxt.cap[f] = cap[f] - free;
            nxt.cap[t] = cap[f] - free;
        }
        
        return nxt;
    }
};

void setmaxcap(int a, int b, int c)
{
    State::max_cap = {1, 2, 3};
}

vector<State> next(State& s)
{
    vector<State> ns;

    for (auto f : BUCKETS)
        for (auto t : BUCKETS)
            ns.push_back(s.pour(f, t));

    auto          end = unique(ns.begin(), ns.end());
    vector<State> unq (ns.begin(), end);
    return unq;
}

vector<State> allstates(State s0)
{
    stack<State> stck;
    stck.push(s0);

    while (! stck.empty())
    {
        State s = stck.pop();
        vectr

int main()
{
    setmaxcap(8, 9, 10);
    
    State s{0,0,10};
    return 0;
}
