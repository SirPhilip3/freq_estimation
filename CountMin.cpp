#include <vector>
#include <random>
// #include "UniversalHash.hpp" //!NOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
#include "KWiseIndependentHashFamily.hpp"
#include "CountMin.hpp"

CountMin::CountMin(float epsilon, float delta) {
    s = std::ceil(2/epsilon);
    t = std::ceil(std::log(1/delta));
    table.resize(t, std::vector<std::uint64_t>(s, 0));
    for (std::size_t i = 0; i < t; ++i) {
        hashFunctions.emplace_back(1, s); // Create a new KWiseIndependentHashFamily with k=1
        // hashFunctions[i].printState(); // Print the state of each hash function
    }
    // hashFunctions.resize(t, UniversalHash(s));
}

void CountMin::insert(std::uint64_t element) {
    for (std::size_t i = 0; i < t; ++i) {
        std::size_t index = hashFunctions[i].hash(element);
        table[i][index]++;
    }
}

std::uint64_t CountMin::estimate(std::uint64_t element) {
    std::uint64_t min_val = std::numeric_limits<std::uint64_t>::max();
    for (std::size_t i = 0; i < t; ++i) {
        std::size_t index = hashFunctions[i].hash(element);
        min_val = std::min(min_val, table[i][index]);
    }
    return min_val;
}

void CountMin::printState() const {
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