#ifndef MISRAGRIES_HPP
#define MISRAGRIES_HPP

#include <vector>

class MisraGries {
private:
    std::vector<std::pair<int, int>> table;
    int k;

public:
    explicit MisraGries(float epsilon);
    void insert(int element);
    int estimate(int element);
    void printState();
    int getK() const;
};

#endif // MISRAGRIES_HPP