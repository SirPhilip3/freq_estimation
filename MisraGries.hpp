#ifndef MISRAGRIES_HPP
#define MISRAGRIES_HPP

#include <vector>
#include <cstdint>


class MisraGries {
private:
    std::vector<std::pair<std::uint64_t, std::uint64_t>> table;
    std::size_t k;

public:
    explicit MisraGries(float epsilon);
    void insert(std::uint64_t element);
    std::uint64_t estimate(std::uint64_t element);
    void printState();
    std::size_t getK() const;
};

#endif // MISRAGRIES_HPP