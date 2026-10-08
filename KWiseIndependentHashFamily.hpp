#ifndef KWISEINDEPENDENTHASH_CPP
#define KWISEINDEPENDENTHASH_CPP

#include <vector>
#include <cstdint>

class KWiseIndependentHashFamily
{
private:
    std::vector<std::uint64_t> polynomialCoefficients;
    std::size_t k; // Degree of the polynomial
    std::size_t outputRange;

    static constexpr std::uint64_t prime = 2147483647; // A large prime number for modulo operation
    
public:
    KWiseIndependentHashFamily(std::size_t k, std::size_t outputRange, int seed);

    std::size_t hash(std::uint64_t x) const; //! maybe change to uint64 if we dont want to deal with negative numbers
};

#endif // !KWISEINDEPENDENTHASH_CPP
