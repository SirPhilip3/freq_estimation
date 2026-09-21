#ifndef SKETCHMANAGER_HPP
#define SKETCHMANAGER_HPP

#include <vector>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <cstdint>
#include <unordered_map>

#include "MisraGries.hpp"
#include "CountMin.hpp"
#include "CountSketch.hpp"


struct ValidationResult {
    int element;
    std::uint64_t exact_count;
    int sketch_estimate;
    int error;
    std::string sketch_name; // Name of the sketch for identification
};


class SketchManager {
private:
    std::unique_ptr<MisraGries> misra_gries;
    std::unique_ptr<CountMin> count_min;
    std::unique_ptr<CountSketch> count_sketch;

    float epsilon;
    float delta;

    mutable std::shared_mutex mtx; 

    std::unordered_map<int, std::uint64_t> exact_counts; // for validation and testing purposes
    bool validation_enabled = true; // Flag to enable/disable validation

public:
    SketchManager(float epsilon, float delta, bool validation) : epsilon(epsilon), delta(delta), validation_enabled(validation) {};
    void enableMisraGries();
    void enableCountMin();
    void enableCountSketch();
    void insert(int element);
    void estimate(int element);
    void printState(); 

    std::vector<ValidationResult> validate(int element);
};

#endif // SKETCHMANAGER_HPP