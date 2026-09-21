#ifndef COUNTSKETCH_HPP
#define COUNTSKETCH_HPP

#include "KWiseIndependentHashFamily.hpp"

class CountSketch
{
private:
    
    std::size_t t, b;

    std::vector<std::vector<int>> table; 
    std::vector<KWiseIndependentHashFamily> bucketHashes; // t hashes from obj to 1-b
    std::vector<KWiseIndependentHashFamily> signHashes; // t hasesh from obj to +1 -1

    int sign(int row, int x) const;
    int bucket(int row, int x) const;
public:
    CountSketch(float error, float delta);
    void insert(int x);
    int estimate(int y) const; // given an element returns an estimate of its frequency

    void printState() const;
};

#endif // !COUNTSKETCH_HPP
