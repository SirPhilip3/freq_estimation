#ifndef COUNTSKETCH_HPP
#define COUNTSKETCH_HPP

#include "KWiseIndependentHashFamily.hpp"

class CountSketch
{
private:
    KWiseIndependentHashFamily hashFunction;
    int z;

    int sign(int x) const;
public:
    CountSketch();
    void insert(int x);
    int estimate(int y) const;
};

#endif // !COUNTSKETCH_HPP
