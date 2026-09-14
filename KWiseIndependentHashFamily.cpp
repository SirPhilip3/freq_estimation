#include <vector>
#include <random>

#include "KWiseIndependentHashFamily.hpp"

// class KWiseIndependentHashFamily
// {
// private:
//     std::vector<int> polynomialCoefficients;
//     int k; // Degree of the polynomial
// public:
//     KWiseIndependentHashFamily(int k);

//     int hash(int x) const;
// };

KWiseIndependentHashFamily::KWiseIndependentHashFamily(int k): k(k) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 2147483647); // should be M -> the number of elements to be hashed but i don't know it yet, so i use big prime number 
    for (int i = 0; i <= k; ++i) {
        polynomialCoefficients.push_back(dis(gen));
    }
}

int KWiseIndependentHashFamily::hash(int x) const {
    long long hashValue = 0;
    long long powerOfX = 1; // x^0

    for (int i = 0; i <= k; ++i) {
        hashValue += polynomialCoefficients[i] * powerOfX;
        powerOfX *= x;
    }

    return static_cast<int>(hashValue % 2147483647); // should be M -> the number of elements to be hashed but i don't know it yet, so i use big prime number 
}