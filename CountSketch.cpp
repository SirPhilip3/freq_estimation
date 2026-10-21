#include "KWiseIndependentHashFamily.hpp"

#include <vector>
#include <cmath>
#include <algorithm>
#include <iostream>

#include "CountSketch.hpp"

//! should use repetition for better accuracy

CountSketch::CountSketch(float error, float delta){
    
    b = std::ceil(3 / std::pow(error, 2)); // number of buckets //! ^2 stra grande before th i pu 4/epsilon^2
    t = std::ceil(std::log(1 / delta)); // number of rows //? before th i put log(2/delta)

    table.resize(t, std::vector<std::int64_t>(b, 0));

    for (std::size_t i = 0; i < t; ++i) {
        bucketHashes.emplace_back(1, b, 42 + i); //? 4-wise independent hash for bucket before
        signHashes.emplace_back(1, 2, 142 + i); //? 4-wise independent hash for sign before
    }

}


int CountSketch::sign(std::size_t row, std::uint64_t x) const {
    return signHashes[row].hash(x) == 0 ? 1 : -1;
}

std::size_t CountSketch::bucket(std::size_t row, std::uint64_t x) const {
    return bucketHashes[row].hash(x);
}

void CountSketch::insert(std::uint64_t x) {
    for (std::size_t i = 0; i < t; ++i) {
        std::size_t bucketIndex = bucket(i, x);
        table[i][bucketIndex] += sign(i, x);
    }
}

std::int64_t CountSketch::estimate(std::uint64_t y) {
    std::vector<std::int64_t> estimates(t);
    for (std::size_t i = 0; i < t; ++i) {
        std::size_t bucketIndex = bucket(i, y);
        estimates[i] = table[i][bucketIndex] * sign(i, y);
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

    // Estimated total memory footprint of this object
    std::size_t tableBytes = t * b * sizeof(std::int64_t);
    std::size_t tableOverheadBytes = sizeof(table) + t * sizeof(std::vector<std::int64_t>); // outer vector + t inner vector headers

    std::size_t hashBytes = 0;
    std::size_t hashHeap = 2 * t * 2 * sizeof(std::uint64_t); // 2 coefficients x (bucket + sign) x t rows
    for (const auto& h : bucketHashes) hashBytes += sizeof(h) + hashHeap * sizeof(std::uint64_t);
    for (const auto& h : signHashes)   hashBytes += sizeof(h) + hashHeap * sizeof(std::uint64_t);
    hashBytes += sizeof(bucketHashes) + sizeof(signHashes); // the vector objects themselves

    std::size_t totalBytes = sizeof(*this) + tableBytes + tableOverheadBytes + hashBytes;

    std::printf("Estimated size of CountSketch object: %zu bytes (table: %zu, hashes: %zu)\n",
                totalBytes, tableBytes, hashBytes);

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