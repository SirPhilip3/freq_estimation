#include "SketchManager.hpp"
#include <iostream>

void SketchManager::enableMisraGries() {
    if (!misra_gries) {
        misra_gries = std::make_unique<MisraGries>(this->epsilon); 
    } else {
        printf("Misra-Gries is already enabled.\n");
    }
}

void SketchManager::enableCountMin() {
    if (!count_min) {
        count_min = std::make_unique<CountMin>(this->epsilon, this->delta); 
    } else {
        printf("CountMin is already enabled.\n");
    }
}

void SketchManager::enableCountSketch() {
    if (!count_sketch) {
        count_sketch = std::make_unique<CountSketch>(this->epsilon, this->delta); 
    } else {
        printf("CountSketch is already enabled.\n");
    }
}

void SketchManager::insert(int element) {
    std::unique_lock lock(mtx); // Lock for thread safety

    if (misra_gries) {
        misra_gries->insert(element);
    }
    if (count_min) {
        count_min->insert(element);
    }
    if (count_sketch) {
        count_sketch->insert(element);
    }
}

void SketchManager::estimate(int element) {
    std::shared_lock lock(mtx); // Shared lock for thread safety
    
    if (misra_gries) {
        int estimate = misra_gries->estimate(element);
        std::cout << "Misra-Gries estimate for " << element << ": " << estimate << std::endl;
    }
    if (count_min) {
        int estimate = count_min->estimate(element);
        std::cout << "CountMin estimate for " << element << ": " << estimate << std::endl;
    }
    if (count_sketch) {
        int estimate = count_sketch->estimate(element);
        std::cout << "CountSketch estimate for " << element << ": " << estimate << std::endl;
    }
}

void SketchManager::printState() {
    std::shared_lock lock(mtx); // Shared lock for thread safety

    if (misra_gries) {
        std::cout << "Misra-Gries state:\n";
        misra_gries->printState();
    }
    if (count_min) {
        std::cout << "CountMin state:\n";
        count_min->printState();
    }
    if (count_sketch) {
        std::cout << "CountSketch state:\n";
        count_sketch->printState();
    }
}