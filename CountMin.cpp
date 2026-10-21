#include <vector>
#include <random>
// #include "UniversalHash.hpp" //!NOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
#include "KWiseIndependentHashFamily.hpp"
#include "CountMin.hpp"

CountMin::CountMin(float epsilon, float delta, const bool conservativeUpdate) : conservativeUpdate(conservativeUpdate) {
    s = std::ceil(2/epsilon);
    t = std::ceil(std::log(1/delta));
    table.resize(t, std::vector<std::uint64_t>(s, 0));
    for (std::size_t i = 0; i < t; ++i) {
        hashFunctions.emplace_back(1, s, 242 + i); // Create a new KWiseIndependentHashFamily with k=1 crea 2-wise independent hash functions
        // hashFunctions[i].printState(); // Print the state of each hash function
    }
}

void CountMin::insert(std::uint64_t element) {
    std::vector<std::size_t> indices(t);
    std::uint64_t minimum = std::numeric_limits<std::uint64_t>::max();

    for (std::size_t i = 0; i < t; ++i) {
        indices[i] = hashFunctions[i].hash(element); // Compute the index for each hash function 
        
        if ( conservativeUpdate ) {
            minimum = std::min(minimum, table[i][indices[i]]); // compute the minimum value across all hash functions for the given element
        }
        // minimum = std::min(minimum, table[i][indices[i]]); // compute the minimum value across all hash functions for the given element
    }

    for (std::size_t i = 0; i < t; ++i) { // iterate over each hash function, or each row of the table
        // std::size_t index = hashFunctions[i].hash(element);
        if (conservativeUpdate) {
            if (table[i][indices[i]] == minimum) {
                ++table[i][indices[i]];
            }
        } else {
            table[i][indices[i]]++;
        }
    }
}

std::int64_t CountMin::estimate(std::uint64_t element) {
    std::uint64_t min_val = std::numeric_limits<std::uint64_t>::max();
    for (std::size_t i = 0; i < t; ++i) {
        std::size_t index = hashFunctions[i].hash(element);
        min_val = std::min(min_val, table[i][index]);
    }
    return static_cast<std::int64_t>(min_val);
}

void CountMin::printState() const {

    std::size_t tableBytes = t * s * sizeof(std::uint64_t);           // counters (heap)
    std::size_t rowHeaders = t * sizeof(std::vector<std::uint64_t>);  // inner vector headers (heap)

    std::size_t hashObjs = hashFunctions.size() * sizeof(KWiseIndependentHashFamily); // hash objects (heap)
    std::size_t hashHeap = t * 2 * sizeof(std::uint64_t);                             // coefficient arrays (heap)

    std::size_t totalBytes = sizeof(*this) + tableBytes + rowHeaders + hashObjs + hashHeap;

    std::printf("Estimated size of CountMin object: %zu bytes (table: %zu, hashes: %zu)\n",
                totalBytes, tableBytes, hashObjs + hashHeap);

    if(t > 10 || s > 10){
        printf("Table too large to print\n");
        return;
    }

    printf("Current state of table:\n");
    for (std::size_t i = 0; i < t; ++i) {
        printf("Row %zu: ", i);
        for (std::size_t j = 0; j < s; ++j) {
            printf("%llu ", static_cast<unsigned long long>(table[i][j]));
        }
        printf("\n");
    }
};

//! maybe range queries here 