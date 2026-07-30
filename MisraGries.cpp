#include <vector>
#include <iostream>
#include <cmath>

class MisraGries {
private:
    std::vector<std::pair<int, int>> table;
    int k;
public:
    MisraGries(float epsilon);
    // MisraGries(int k);
    void insert(int element);
    int estimate(int element);

    void printState();
    int getK() const;
};

// epsilon is the desired error rate
MisraGries::MisraGries(float epsilon) : k(std::ceil(1/epsilon)) {}

// MisraGries::MisraGries(int k) : k(k) {}

int MisraGries::getK() const {
    return k;
}

void MisraGries::insert(int element) {
    //! unoptimized implementation, as in the theory

    MisraGries::printState();

    bool found = false;
    for (auto& pair : table){
        if (pair.first == element) {
            pair.second++;
            found = true;
            continue;
        }
    }
    if(!found){
        table.push_back({element, 1});
    }
    if(table.size() == k) {
        for (auto it = table.begin(); it != table.end();) {
            it->second--;
            ++it;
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

int MisraGries::estimate(int element) {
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
        printf("(%d, %d) ", pair.first, pair.second);
    }
    printf("\n");
}