#ifndef MISRAGRIES_HPP
#define MISRAGRIES_HPP

#include <vector>
#include <cstdint>
#include <unordered_map>
#include "Sketch.hpp"


class MisraGries : public Sketch
{
private:
    // std::vector<std::pair<std::uint64_t, std::uint64_t>> table;
    std::unordered_map<std::uint64_t, std::uint64_t> table;
    std::size_t k;

public:
    explicit MisraGries(float epsilon);
    void insert(std::uint64_t element) override;
    std::int64_t estimate(std::uint64_t element) override; //! should be uint64_t
    void printState();
    std::size_t getK() const;
};

#endif // MISRAGRIES_HPP