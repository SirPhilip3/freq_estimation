#include <vector>
#include <random>
#include "UniversalHash.hpp"
#include "CountMin.hpp"

// class CountMin
// {
// private:
//     int t, s;
//     std::vector<std::vector<int>> table;
//     std::vector<UniversalHash> hashFunctions;
// public:
//     CountMin(float epsilon, float delta);
//     // CountMin(int t, int s);
//     void insert(int element);
//     int estimate(int element); // given an element returns an estimate of its frequency

//     void printTable();
//     int getT() const { return t; }
//     int getS() const { return s; }
// };

CountMin::CountMin(float epsilon, float delta) {
    s = std::ceil(2/epsilon);
    t = std::ceil(std::log(1/delta));
    table.resize(t, std::vector<int>(s, 0));
    for (int i = 0; i < t; ++i) {
        hashFunctions.emplace_back(s);
        hashFunctions[i].printState(); // Print the state of each hash function
    }
    // hashFunctions.resize(t, UniversalHash(s));
}

// CountMin::CountMin(int t, int s): t(t), s(s) {
//     table.resize(t, std::vector<int>(s, 0));
//     hashFunctions.resize(t, UniversalHash(s));
// };

void CountMin::insert(int element) {
    for (int i = 0; i < t; ++i) {
        int index = hashFunctions[i].hash(element);
        table[i][index]++;
    }
}

int CountMin::estimate(int element) {
    int min_val = std::numeric_limits<int>::max();
    for (int i = 0; i < t; ++i) {
        int index = hashFunctions[i].hash(element);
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
    for (int i = 0; i < t; ++i) {
        printf("Row %d: ", i);
        for (int j = 0; j < s; ++j) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }
};