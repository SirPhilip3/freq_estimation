#ifndef SKETCHMANAGER_HPP
#define SKETCHMANAGER_HPP

#include <vector>
#include <memory>
#include <mutex>
#include <shared_mutex>

#include "MisraGries.hpp"
#include "CountMin.hpp"
#include "CountSketch.hpp"

class SketchManager {
private:
    std::unique_ptr<MisraGries> misra_gries;
    std::unique_ptr<CountMin> count_min;
    std::unique_ptr<CountSketch> count_sketch;

    float epsilon;
    float delta;

    mutable std::shared_mutex mtx; 

public:
    SketchManager(float epsilon, float delta) : epsilon(epsilon), delta(delta) {};
    void enableMisraGries();
    void enableCountMin();
    void enableCountSketch();
    void insert(int element);
    void estimate(int element);
    void printState(); 
};

#endif // SKETCHMANAGER_HPP