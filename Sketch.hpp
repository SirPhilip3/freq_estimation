#ifndef SKETCH_HPP
#define SKETCH_HPP

#include <cstdint>

class Sketch {
public:
    virtual ~Sketch() = default;

    virtual void insert(std::uint64_t element) = 0;
    virtual std::int64_t estimate(std::uint64_t element) = 0;
};

#endif