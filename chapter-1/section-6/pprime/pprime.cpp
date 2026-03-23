
/*
ID: alextsi2
TASK: pprime
LANG: C++20
*/
#include <algorithm>
#include <array>
#include <cstdint>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string>
#include <stack>
#include <vector>

// Upper Bound for the prime counting function,
// number of primes less that 1_000_000_000
// (source: https://en.wikipedia.org/wiki/Prime-counting_function#Inequalities)
constexpr uint64_t pfc_upbound = 31623;
constexpr uint64_t   max_digits  = 5;

constexpr std::array<char, 4> last_digits  = {'1', '3', '7', '9'};
constexpr std::array<char, 10> all_digits  = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

struct Half
{
    std::array<char, max_digits> digits;
    uint64_t                     size = 0;

    Half operator<< (char digit)
    {
        Half r{digits, size};
        r.digits[r.size++] = digit;
        return r;
    }

    std::string to_string()
    {
        std::string s(digits.begin(), digits.begin()+size);
        return s;
    }
};

std::vector<Half> gen_halfs(uint64_t n_digits)
// Pre-condition: n_digits >= 1.
{
    std::stack<Half>  stack;
    std::vector<Half> result;
    Half              h;

    stack.push(h);
    while ( ! stack.empty() )
    {
        h = stack.top();
        stack.pop();
        switch (n_digits - h.size)
        {
            case 0:  result.push_back(h);
                     break;
            case 1:  for (auto l : last_digits)
                         stack.push( h << l);
                     break;
            default: for (auto d : all_digits)
                         stack.push(h << d);
                     break;
        }
    }
    return result;
}
    
std::string h2pal(Half h, uint64_t n)
// Pre-condition: n >= 2.
{
    std::string right(h.digits.begin(), h.digits.begin() + h.size);
    
    std::string left = (n % 2) == 0
        ? std::string(right.rbegin(), right.rend())
        : std::string(right.rbegin(), right.rend()-1);
    return left + right;
}


std::vector<uint64_t> gen_palindromes(uint64_t n_digits)
{
    std::vector<Half>     halfs = gen_halfs( (n_digits + 1) / 2 );
    std::vector<uint64_t> result(halfs.size()); 

    std::transform(halfs.begin(), halfs.end(), result.begin(),
                   [n_digits](Half h)
                   {
                       auto f = h2pal(h, n_digits);
                       auto n = std::stoull(f);
                       return static_cast<uint64_t>(n);
                    });
    return result;
}

bool is_prime(uint64_t x)
{
    uint64_t f = 2;
    while( f <= std::ceil(std::sqrt(x)) )
    {
        if (x % f == 0)
            return false;
        f++;
    }
    return true;
}

std::vector<uint64_t> prime_palindromes(uint64_t a, uint64_t b)
// Pre-condition: a < b.
{
    std::vector<uint64_t> palindromes = {1, 3, 5, 7, 9};
    std::vector<uint64_t> out;

    auto predicate = [a, b](uint64_t x) {
        return (a <= x) && (x <= b) && (is_prime(x));
    };

    for (uint64_t n_digits = 2; n_digits <= 10; n_digits++)
    {
        auto pals = gen_palindromes(n_digits);
        palindromes.insert(palindromes.end(), pals.begin(), pals.end());
    }

    std::copy_if(palindromes.begin(),
                 palindromes.end(),
                 std::back_inserter(out),
                 predicate);
    return out;
}

int main()
{
    uint64_t a, b;

    std::ifstream fin("pprime.in");
    fin >> a >> b;
    fin.close();

    std::vector<uint64_t> pprimes = prime_palindromes(a, b);
    std::sort(pprimes.begin(), pprimes.end());

    std::ofstream fout ("pprime.out");
    for (auto pp : pprimes)
        fout << pp << std::endl;
    fout.close();

    return 0;
}


