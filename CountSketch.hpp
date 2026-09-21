#ifndef COUNTSKETCH_HPP
#define COUNTSKETCH_HPP

#include <cstdint>

#include "KWiseIndependentHashFamily.hpp"

class CountSketch
{
private:
    
    std::size_t t, b;

    std::vector<std::vector<std::int64_t>> table; 
    std::vector<KWiseIndependentHashFamily> bucketHashes; // t hashes from obj to 1-b
    std::vector<KWiseIndependentHashFamily> signHashes; // t hasesh from obj to +1 -1

    int sign(std::size_t row, std::uint64_t x) const;
    std::size_t bucket(std::size_t row, std::uint64_t x) const;
public:
    CountSketch(float error, float delta);
    void insert(std::uint64_t x);
    std::int64_t estimate(std::uint64_t y) const; // given an element returns an estimate of its frequency

    void printState() const;
};

#endif // !COUNTSKETCH_HPP
