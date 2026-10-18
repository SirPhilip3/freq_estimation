#include <vector>
#include <iostream>
#include <cmath>

#include "MisraGries.hpp"

// epsilon is the desired error rate
MisraGries::MisraGries(float epsilon) : k(std::ceil(1/epsilon)) {
    table.reserve(k);
}

std::size_t MisraGries::getK() const {
    return k;
}

void MisraGries::insert(std::uint64_t element) {
    //! unoptimized implementation, as in the theory

    // MisraGries::printState();

    auto it = table.find(element);
    if(it != table.end()) {
        it->second++;
        return;
    }

    // for (auto& pair : table){
    //     if (pair.first == element) {
    //         pair.second++;
    //         return;
    //     }
    // }
    
    // if(table.size() < k) {
    //     table.insert({element, 1});
    // }

    if(table.size() < k) {
        table[element] = 1;
        return;
    }

    //! after this the table alread has k elements, so we need to decrement all counts and remove any that reach zero

    // if(table.size() == k) {
    //     for (auto& pair : table) {
    //         pair.second--;
    //     }
    // }
    
    for (auto it = table.begin(); it != table.end();) {
        it->second--;
        if (it->second == 0) {
            it = table.erase(it);
        } else {
            ++it;
        }
    }
}

std::int64_t MisraGries::estimate(std::uint64_t element) { //! should be uint64_t
    // for (const auto& pair : table) {
    //     if (pair.first == element) {
    //         return pair.second;
    //     }
    // }

    if (table.find(element) != table.end()) {
        return table[element];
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