#include <vector>
#include <iostream>
#include <cmath>

#include "MisraGries.hpp"

// epsilon is the desired error rate
MisraGries::MisraGries(float epsilon) : k(std::ceil(1/epsilon)) {}

std::size_t MisraGries::getK() const {
    return k;
}

void MisraGries::insert(std::uint64_t element) {
    //! unoptimized implementation, as in the theory

    // MisraGries::printState();

    for (auto& pair : table){
        if (pair.first == element) {
            pair.second++;
            return;
        }
    }
    
    if(table.size() < k) {
        table.push_back({element, 1});
    }

    if(table.size() == k) {
        for (auto& pair : table) {
            pair.second--;
        }
    }
    
    for (auto it = table.begin(); it != table.end();) {
        if (it->second == 0) {
            it = table.erase(it);
        } else {
            ++it;
        }
    }
}

std::int64_t MisraGries::estimate(std::uint64_t element) { //! should be uint64_t
    for (const auto& pair : table) {
        if (pair.first == element) {
            return pair.second;
        }
    }
    return 0;
}

void MisraGries::printState() {
    printf("Current state of table: ");
    for (const auto& pair : table) {
        std::cout << "(" << pair.first << ", " << pair.second << ") ";
    }
    std::cout << std::endl;
}