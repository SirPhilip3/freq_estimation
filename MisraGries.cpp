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

    auto it = table.find(element);
    if(it != table.end()) {
        it->second++;
        return;
    }

    if(table.size() < k) {
        table[element] = 1;
        return;
    }

    // after this the table alread has k elements, so we need to decrement all counts and remove any that reach zero
    
    for (auto it = table.begin(); it != table.end();) {
        it->second--;
        if (it->second == 0) {
            it = table.erase(it);
        } else {
            ++it;
        }
    }
}

std::int64_t MisraGries::estimate(std::uint64_t element) { 

    if (table.find(element) != table.end()) {
        return table[element];
    }
    return 0;
}

// void MisraGries::printState() { 

//     // per node: the stored pair + the "next" pointer of the singly linked node 
//     std::size_t nodeSize     = sizeof(std::pair<const std::uint64_t, std::uint64_t>) + sizeof(void*);
//     std::size_t nodesBytes   = table.size() * nodeSize;                 // currently stored entries
//     std::size_t bucketsBytes = table.bucket_count() * sizeof(void*);    // bucket array

//     std::size_t totalBytes = sizeof(*this) + nodesBytes + bucketsBytes;

//     // worst case: the table is full (k entries)
//     std::size_t maxBytes = sizeof(*this) + k * nodeSize + bucketsBytes;

//     std::printf("Estimated size of MisraGries object: %zu bytes now (%zu entries, max %zu bytes at k=%zu)\n",
//                 totalBytes, table.size(), maxBytes, k);

//     printf("Current state of table: ");
//     for (const auto& pair : table) {
//         std::cout << "(" << pair.first << ", " << pair.second << ") ";
//     }
//     std::cout << std::endl;
// }

void MisraGries::printState() { //! Fixed version with more accurate memory estimation

    // per node: the stored pair + the "next" pointer (libstdc++, no cached hash for integer keys)
    std::size_t nodeSize = sizeof(std::pair<const std::uint64_t, std::uint64_t>) + sizeof(void*);

    // current state
    std::size_t nodesBytes   = table.size() * nodeSize;
    std::size_t bucketsBytes = table.bucket_count() * sizeof(void*);
    std::size_t totalBytes   = sizeof(*this) + nodesBytes + bucketsBytes;

    // worst case: the table is full (k entries), with enough buckets to hold k entries
    // without exceeding max_load_factor
    std::size_t neededBuckets = static_cast<std::size_t>(std::ceil(k / table.max_load_factor()));
    std::size_t maxBuckets    = std::max(table.bucket_count(), neededBuckets);
    std::size_t maxBytes      = sizeof(*this) + k * nodeSize + maxBuckets * sizeof(void*);

    std::printf("Estimated size of MisraGries object: %zu bytes now (%zu entries, max %zu bytes at k=%zu)\n",
                totalBytes, table.size(), maxBytes, k);

    printf("Current state of table: ");
    for (const auto& pair : table) {
        std::cout << "(" << pair.first << ", " << pair.second << ") ";
    }
    std::cout << std::endl;
}