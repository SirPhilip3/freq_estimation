#ifndef COUNTMIN_HPP
#define COUNTMIN_HPP

#include <vector>
// #include "UniversalHash.hpp"
#include "KWiseIndependentHashFamily.hpp"

class CountMin
{
private:
    int t, s;
    std::vector<std::vector<int>> table;
    std::vector<KWiseIndependentHashFamily> hashFunctions;
public:
    CountMin(float epsilon, float delta);
    // CountMin(int t, int s);
    void insert(int element);
    int estimate(int element);

    void printState() const;
    int getT() const { return t; }
    int getS() const { return s; }
};

#endif // !COUNTMIN_HPP