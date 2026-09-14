#include "SketchManager.hpp"
#include <iostream>

SketchManager::SketchManager(float epsilon, float delta) {
    this->epsilon = epsilon;
    this->delta = delta;
}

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