#include "KWiseIndependentHashFamily.hpp"

//! should use repetition for better accuracy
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

CountSketch::CountSketch(): hashFunction(4), z(0) {}

int CountSketch::sign(int x) const {
    return (hashFunction.hash(x) % 2 == 0) ? 1 : -1;
}

void CountSketch::insert(int x) {
    z += sign(x);
}

int CountSketch::estimate(int y) const {
    return z * sign(y);
}