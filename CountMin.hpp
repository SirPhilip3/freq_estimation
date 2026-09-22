#ifndef COUNTMIN_HPP
#define COUNTMIN_HPP

#include <vector>
#include <cstdint>
// #include "UniversalHash.hpp"
#include "KWiseIndependentHashFamily.hpp"

class CountMin
{
private:
    std::size_t t, s;
    std::vector<std::vector<std::uint64_t>> table;
    std::vector<KWiseIndependentHashFamily> hashFunctions;

    bool conservativeUpdate = false; // Default to conservative update
public:
    CountMin(float epsilon, float delta, bool conservativeUpdate = false);
    // CountMin(int t, int s);
    void insert(std::uint64_t element);
    std::uint64_t estimate(std::uint64_t element);

    void printState() const;
    std::size_t getT() const { return t; }
    std::size_t getS() const { return s; }
};

#endif // !COUNTMIN_HPP