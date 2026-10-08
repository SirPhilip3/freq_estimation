#include <vector>
#include <random>
#include <cstdint>

#include "KWiseIndependentHashFamily.hpp"
KWiseIndependentHashFamily::KWiseIndependentHashFamily(std::size_t k, std::size_t outputRange, int seed): k(k), outputRange(outputRange) {
    // std::random_device rd;
    //! set seed to 42 for reproducibility
    std::mt19937_64 gen(seed); 
    std::uniform_int_distribution<> dis(0, prime-1); // should be M -> the number of elements to be hashed but i don't know it yet, so i use big prime number 
    for (std::size_t i = 0; i <= k; ++i) {
        polynomialCoefficients.push_back(dis(gen));
    }
}

std::size_t KWiseIndependentHashFamily::hash(std::uint64_t x) const {
    std::uint64_t hashValue = 0;
    std::uint64_t powerOfX = 1; // x^0
    std::uint64_t reducedX = x % prime; //! maybe for negative values not so good 

    for (auto it = polynomialCoefficients.rbegin(); it != polynomialCoefficients.rend(); ++it) {
        hashValue = (hashValue * reducedX + *it) % prime;
        // hashValue += polynomialCoefficients[i] * powerOfX;
        // powerOfX *= x;
    }

    return static_cast<std::size_t>(hashValue % outputRange); // should be M -> the number of elements to be hashed but i don't know it yet, so i use big prime number 
}