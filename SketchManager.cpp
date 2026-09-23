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

void SketchManager::enableCountMinCU(){
    if (!count_min_cu) {
        count_min_cu = std::make_unique<CountMin>(this->epsilon, this->delta, true); //! true is for conservative updates
    } else {
        printf("CountMinCU is already enabled.\n");
    }
}

void SketchManager::enableCountSketch() {
    if (!count_sketch) {
        count_sketch = std::make_unique<CountSketch>(this->epsilon, this->delta); 
    } else {
        printf("CountSketch is already enabled.\n");
    }
}

void SketchManager::insert(std::uint64_t element) {
    std::unique_lock lock(mtx); // Lock for thread safety
    
    if (validation_enabled) {
        ++this->exact_counts[element]; // Update exact count for validation
    }

    if (misra_gries) misra_gries->insert(element);
    if (count_min) count_min->insert(element);
    if (count_min_cu) count_min_cu->insert(element);
    if (count_sketch) count_sketch->insert(element);
}

void SketchManager::estimate(std::uint64_t element) {
    std::shared_lock lock(mtx); // Shared lock for thread safety
    
    if (misra_gries) {
        std::uint64_t estimate = misra_gries->estimate(element);
        std::cout << "Misra-Gries estimate for " << element << ": " << estimate << std::endl;
    }
    if (count_min) {
        std::uint64_t estimate = count_min->estimate(element);
        std::cout << "CountMin estimate for " << element << ": " << estimate << std::endl;
    }
    if (count_min_cu) {
        std::uint64_t estimate = count_min_cu->estimate(element);
        std::cout << "CountMinCU estimate for " << element << ": " << estimate << std::endl;
    }
    if (count_sketch) {
        std::int64_t estimate = count_sketch->estimate(element);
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
    if (count_min_cu) {
        std::cout << "CountMinCU state:\n";
        count_min_cu->printState();
    }
    if (count_sketch) {
        std::cout << "CountSketch state:\n";
        count_sketch->printState();
    }
}

std::vector<ValidationResult> SketchManager::validate(std::uint64_t element) {
    std::shared_lock lock(mtx); // Shared lock for thread safety

    std::vector<ValidationResult> results;

    if (misra_gries) { // more modular to avoid repetition, but for now it's fine
        ValidationResult result;
        result.sketch_name = "Misra-Gries";
        result.element = element;
        result.exact_count = this->exact_counts[element];
        result.sketch_estimate = misra_gries->estimate(element);
        result.error = result.sketch_estimate - static_cast<std::int64_t>(result.exact_count);
        results.push_back(result);
    }
    if (count_min) {
        ValidationResult result;
        result.sketch_name = "CountMin";
        result.element = element;
        result.exact_count = this->exact_counts[element];
        result.sketch_estimate = count_min->estimate(element);
        result.error = result.sketch_estimate - static_cast<std::int64_t>( result.exact_count);
        results.push_back(result);
    }
    if (count_min_cu) {
        ValidationResult result;
        result.sketch_name = "CountMinCU";
        result.element = element;
        result.exact_count = this->exact_counts[element];
        result.sketch_estimate = count_min_cu->estimate(element);
        result.error = result.sketch_estimate - static_cast<std::int64_t>(result.exact_count);
        results.push_back(result);
    }
    if (count_sketch) {
        ValidationResult result;
        result.sketch_name = "CountSketch";
        result.element = element;
        result.exact_count = this->exact_counts[element];
        result.sketch_estimate = count_sketch->estimate(element);
        result.error = result.sketch_estimate - static_cast<std::int64_t>(result.exact_count);
        results.push_back(result);
    }

    return results;
}