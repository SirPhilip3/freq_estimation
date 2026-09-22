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
    std::uint64_t element;
    std::uint64_t exact_count;
    std::int64_t sketch_estimate;
    std::int64_t error;
    std::string sketch_name; // Name of the sketch for identification
};


class SketchManager {
private:
    std::unique_ptr<MisraGries> misra_gries;
    std::unique_ptr<CountMin> count_min;
    std::unique_ptr<CountMin> count_min_cu;
    std::unique_ptr<CountSketch> count_sketch;

    float epsilon;
    float delta;

    mutable std::shared_mutex mtx; 

    std::unordered_map<std::uint64_t, std::uint64_t> exact_counts; // for validation and testing purposes
    
public:

    bool validation_enabled = true; // Flag to enable/disable validation
    SketchManager(float epsilon, float delta, bool validation) : epsilon(epsilon), delta(delta), validation_enabled(validation) {};
    void enableMisraGries();
    void enableCountMin();
    void enableCountMinCU();
    void enableCountSketch();
    void insert(std::uint64_t element);
    void estimate(std::uint64_t element);
    void printState(); 

    std::vector<ValidationResult> validate(std::uint64_t element);
};

#endif // SKETCHMANAGER_HPP