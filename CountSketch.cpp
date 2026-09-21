#include "KWiseIndependentHashFamily.hpp"

#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>

#include "CountSketch.hpp"

//! should use repetition for better accuracy

CountSketch::CountSketch(float error, float delta){
    
    b = std::ceil(4 / error);
    t = std::ceil(std::log(2 / delta));

    table.resize(t, std::vector<int>(b, 0));

    for (int i = 0; i < t; ++i) {
        bucketHashes.emplace_back(4); // 1-wise independent hash for bucket
        signHashes.emplace_back(4); // 1-wise independent hash for sign
    }

}

int CountSketch::sign(int row, int x) const {
    return (((signHashes[row].hash(x) % 2)+2)%2 == 0) ? 1 : -1;
}

int CountSketch::bucket(int row, int x) const {
    return ((bucketHashes[row].hash(x) % b)+b)%b; //! +b %b to ensure non-negative index MAYBE WRONG FIX
}

void CountSketch::insert(int x) {
    for (int i = 0; i < t; ++i) {
        int bucketIndex = bucket(i, x);
        int signValue = sign(i, x);
        table[i][bucketIndex] += signValue;
    }
}

int CountSketch::estimate(int y) const {
    std::vector<int> estimates(t);
    for (int i = 0; i < t; ++i) {
        int bucketIndex = bucket(i, y);
        int signValue = sign(i, y);
        estimates[i] = table[i][bucketIndex] * signValue;
    }

    // Compute the median of the estimates
    std::sort(estimates.begin(), estimates.end());
    if (t % 2 == 0) {
        return (estimates[t / 2 - 1] + estimates[t / 2]) / 2;
    } else {
        return estimates[t / 2];
    }
}

void CountSketch::printState() const {
    if(t > 10 || b > 10){
        printf("Table too large to print\n");
        return;
    }
    for (int i = 0; i < t; ++i) {
        for (int j = 0; j < b; ++j) {
            std::cout << table[i][j] << " ";
        }
        std::cout << std::endl;
    }
}