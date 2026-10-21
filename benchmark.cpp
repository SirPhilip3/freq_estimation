#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <unordered_map>

#include "TUI.hpp"
#include "SketchManager.hpp"
#include "OfflineStreamService.hpp"
#include "MisraGries.hpp"
#include "CountMin.hpp"
#include "CountSketch.hpp"
#include "Sketch.hpp"
#include <chrono>

// setup txt formate : 
// first line: epsilon
// second line: delta
// third line: validation_enabled (1 or 0)
// fourth line: sketches to enable (ms,cm,cmu,cs) separated by , no spaces
//todo fifth line: input stream (stdin or file path) NOT IMPLEMENTED YET MAYBE TO IMPLEMENT LATER

std::size_t current_rss_kib() {
    std::ifstream status("/proc/self/status");
    std::string line;

    while (std::getline(status, line)) {
        std::istringstream fields(line);
        std::string name;
        std::size_t value;
        std::string unit;

        fields >> name >> value >> unit;

        if (name == "VmRSS:") {
            return value;
        }
    }

    return 0;
}

struct CountMinBoundMetrics {
    std::size_t violations = 0;
    std::int64_t maximum_overestimate = 0;
    double allowed_error = 0.0;
};

CountMinBoundMetrics check_count_min_bounds(
    CountMin& sketch,
    const std::unordered_map<std::uint64_t, std::uint64_t>& exact_counts,
    std::size_t total_items,
    double epsilon
) {
    CountMinBoundMetrics metrics;
    metrics.allowed_error = epsilon * static_cast<double>(total_items);

    for (const auto& [key, exact_count] : exact_counts) {
        const auto estimate = sketch.estimate(key);
        const auto error =
            estimate - static_cast<std::int64_t>(exact_count);

        // Count-Min should never underestimate.
        // Its additive error should be at most epsilon * N.
        if (estimate < static_cast<std::int64_t>(exact_count) ||
            static_cast<double>(error) > metrics.allowed_error) {
            ++metrics.violations;
        }

        metrics.maximum_overestimate =
            std::max(metrics.maximum_overestimate, error);
    }

    return metrics;
}

struct MisraGriesBoundMetrics {
    std::size_t violations = 0;
    std::int64_t maximum_underestimate = 0;
    double allowed_error = 0.0;
};

MisraGriesBoundMetrics check_misra_gries_bounds(
    MisraGries& sketch,
    const std::unordered_map<std::uint64_t, std::uint64_t>& exact_counts,
    std::size_t total_items,
    double epsilon
) {
    MisraGriesBoundMetrics metrics;
    metrics.allowed_error = epsilon * static_cast<double>(total_items);

    for (const auto& [key, exact_count] : exact_counts) {
        const auto estimate = sketch.estimate(key);
        const auto error =
            static_cast<std::int64_t>(exact_count) - estimate;

        if (estimate > static_cast<std::int64_t>(exact_count) ||
            static_cast<double>(error) > metrics.allowed_error) {
            ++metrics.violations;
        }

        metrics.maximum_underestimate =
            std::max(metrics.maximum_underestimate, error);
    }

    return metrics;
}

struct CountSketchBoundMetrics {
    std::size_t violations = 0;
    std::int64_t maximum_absolute_error = 0;
    double allowed_error = 0.0;
};

CountSketchBoundMetrics check_count_sketch_bounds(
    CountSketch& sketch,
    const std::unordered_map<std::uint64_t, std::uint64_t>& exact_counts,
    double epsilon
) {
    CountSketchBoundMetrics metrics;

    double frequency_l2_squared = 0.0;
    for (const auto& [key, count] : exact_counts) {
        frequency_l2_squared +=
            static_cast<double>(count) * static_cast<double>(count);
    }

    metrics.allowed_error =
        epsilon * std::sqrt(frequency_l2_squared);

    for (const auto& [key, exact_count] : exact_counts) {
        const auto estimate = sketch.estimate(key);
        const auto error = std::abs(
            estimate - static_cast<std::int64_t>(exact_count)
        );

        if (static_cast<double>(error) > metrics.allowed_error) {
            ++metrics.violations;
        }

        metrics.maximum_absolute_error =
            std::max(metrics.maximum_absolute_error, error);
    }

    return metrics;
}

struct ErrorMetrics {
    double mae = 0.0;
    double rmse = 0.0;
    std::int64_t maximum_absolute_error = 0;
    double estimate_ms = 0.0;
};

//! to remove if use non-IPv4 input stream
std::uint32_t ipv4_to_uint32_(const std::string& ip) {
    std::stringstream ss(ip);
    std::string part;
    std::uint32_t out = 0;
    int shift = 24;

    while (std::getline(ss, part, '.')) {
        unsigned int octet = std::stoul(part);
        out |= (static_cast<std::uint32_t>(octet) << shift);
        shift -= 8;
    }

    return out;
}

//! to remove if use non-IPv4 input stream
std::vector<std::uint64_t> read_ip_stream(std::istream& input) {
    std::vector<std::uint64_t> keys;

    std::string line;
    std::getline(input, line); // Skip CSV header.

    while (std::getline(input, line)) {
        std::stringstream ss(line);
        std::string field;

        std::getline(ss, field, ','); // Row number
        std::getline(ss, field, ','); // Flow ID
        std::getline(ss, field, ','); // Source IP

        keys.push_back(ipv4_to_uint32_(field));
    }

    return keys;
}

std::vector<std::uint64_t> read_stream(std::istream& input) {
    std::vector<std::uint64_t> keys;

    std::uint64_t key;
    while (input >> key) {
        keys.push_back(key);
    }

    return keys;
}

std::unordered_map<std::uint64_t, std::uint64_t>make_exact_counts(const std::vector<std::uint64_t>& keys) {
    std::unordered_map<std::uint64_t, std::uint64_t> counts;

    for (auto key : keys) {
        ++counts[key];
    }

    return counts;
}

double measure_insertion_ms(Sketch& sketch, const std::vector<std::uint64_t>& keys){
    
    const auto start = std::chrono::steady_clock::now();

    std::printf("Before sketch insertion: %zu KiB\n", current_rss_kib());

    for (const auto key : keys) {
        sketch.insert(key);
    }

    std::printf("After sketch insertion: %zu KiB\n", current_rss_kib());
    
    const auto end = std::chrono::steady_clock::now();

    return std::chrono::duration<double, std::milli>(end - start).count();
}

ErrorMetrics calculate_errors(
    Sketch& sketch,
    const std::unordered_map<std::uint64_t, std::uint64_t>& exact_counts
) {
    ErrorMetrics metrics;

    if (exact_counts.empty()) {
        return metrics;
    }

    // 1) Timed estimate-only pass
    std::vector<std::int64_t> estimates;
    estimates.resize(exact_counts.size());

    std::size_t i = 0;
    auto start = std::chrono::steady_clock::now();
    for (const auto& [key, exact_count] : exact_counts) {
        estimates[i++] = sketch.estimate(key);
    }
    auto end = std::chrono::steady_clock::now();
    metrics.estimate_ms = std::chrono::duration<double, std::milli>(end - start).count();

    // 2) Untimed error pass
    double absolute_error_sum = 0.0;
    double squared_error_sum = 0.0;
    metrics.maximum_absolute_error = 0;

    i = 0;
    for (const auto& [key, exact_count] : exact_counts) {
        const std::int64_t estimate = estimates[i++];
        const std::int64_t error = estimate - static_cast<std::int64_t>(exact_count);
        const std::int64_t abs_error = std::abs(error);

        absolute_error_sum += static_cast<double>(abs_error);
        squared_error_sum += static_cast<double>(error) * static_cast<double>(error);
        metrics.maximum_absolute_error = std::max(metrics.maximum_absolute_error, abs_error);
    }

    const double n = static_cast<double>(exact_counts.size());
    metrics.mae = absolute_error_sum / n;
    metrics.rmse = std::sqrt(squared_error_sum / n);

    // const auto start = std::chrono::steady_clock::now();

    // for (const auto& [key, exact_count] : exact_counts) {
    //     const std::int64_t estimate = sketch.estimate(key);

    //     const std::int64_t error =
    //         estimate - static_cast<std::int64_t>(exact_count);

    //     const std::int64_t absolute_error =
    //         std::abs(error);

    //     absolute_error_sum +=
    //         static_cast<double>(absolute_error);

    //     const double error_as_double =
    //         static_cast<double>(error);

    //     squared_error_sum +=
    //         error_as_double * error_as_double;

    //     metrics.maximum_absolute_error =
    //         std::max(
    //             metrics.maximum_absolute_error,
    //             absolute_error
    //         );
    // }

    // const auto end = std::chrono::steady_clock::now();

    // metrics.estimate_ms = std::chrono::duration<double, std::milli>(end - start).count();

    // const double count = static_cast<double>(exact_counts.size());

    // metrics.mae = absolute_error_sum / count;
    // metrics.rmse = std::sqrt(squared_error_sum / count);

    return metrics;
}

int main() {

    float epsilon = 0.0005f;
    float delta = 0.0005f;
    // bool validation_enabled = false; 

    printf("started reading");

    std::vector<std::uint64_t> keys = read_stream(std::cin);
    std::unordered_map<std::uint64_t, std::uint64_t> exact_counts = make_exact_counts(keys);

    printf("Read keys from input stream\n");

    //! MS
    std::printf("Before Misra-Gries: %zu KiB\n", current_rss_kib());

    MisraGries misra_gries(epsilon);

    std::printf("After Misra-Gries initialization: %zu KiB\n", current_rss_kib());

    misra_gries.printState();

    auto insertion_time_ms_ms = measure_insertion_ms(misra_gries, keys);

    ErrorMetrics metrics_ms = calculate_errors(misra_gries, exact_counts);

    const auto mg_bounds = check_misra_gries_bounds(
        misra_gries,
        exact_counts,
        keys.size(),
        epsilon
    );

    printf(
        "Misra-Gries bound violations: %zu, max underestimate: %lld, allowed: %.3f\n",
        mg_bounds.violations,
        static_cast<long long>(mg_bounds.maximum_underestimate),
        mg_bounds.allowed_error
    );
    
    //! CM
    std::printf("Before Count-Min: %zu KiB\n", current_rss_kib());
    CountMin count_min(epsilon, delta);
    std::printf("After Count-Min initialization: %zu KiB\n", current_rss_kib());
    count_min.printState();
    auto insertion_time_ms_cm = measure_insertion_ms(count_min, keys);
    ErrorMetrics metrics_cm = calculate_errors(count_min, exact_counts);

    const auto bounds = check_count_min_bounds(
        count_min,
        exact_counts,
        keys.size(),
        epsilon
    );

    printf(
        "Count-Min bound violations: %zu, max overestimate: %lld, allowed: %.3f\n",
        bounds.violations,
        static_cast<long long>(bounds.maximum_overestimate),
        bounds.allowed_error
    );

    // //! CMU
    std::printf("Before Count-Min (Conservative): %zu KiB\n", current_rss_kib());
    CountMin count_min_conservative(epsilon, delta, true);
    std::printf("After Count-Min (Conservative) initialization: %zu KiB\n", current_rss_kib());
    count_min_conservative.printState();
    auto insertion_time_ms_cmu = measure_insertion_ms(count_min_conservative, keys);
    ErrorMetrics metrics_cmu = calculate_errors(count_min_conservative, exact_counts);
    // no bound computation for conservative updated


    // ! CS
    std::printf("Before Count-Sketch: %zu KiB\n", current_rss_kib());
    CountSketch count_sketch(epsilon, delta); //! int64 vs uint64_t in return, can return negative values
    //! ho cambiato a int64 tutti gli uint64_t in return, perche countsketch puo ritornare valori negativi
    std::printf("After Count-Sketch initialization: %zu KiB\n", current_rss_kib());
    count_sketch.printState();
    auto insertion_time_ms_cs = measure_insertion_ms(count_sketch, keys);
    ErrorMetrics metrics_cs = calculate_errors(count_sketch, exact_counts);

    const auto cs_bounds = check_count_sketch_bounds(
        count_sketch,
        exact_counts,
        epsilon
    );

    printf(
        "Count-Sketch bound violations: %zu, max absolute error: %lld, allowed: %.3f\n",
        cs_bounds.violations,
        static_cast<long long>(cs_bounds.maximum_absolute_error),
        cs_bounds.allowed_error
    );

    printf("Misra-Gries: Insertion Time (ms): %.3f, MAE: %.3f, RMSE: %.3f, Max AE: %lld, Estimation Time (ms): %.3f\n",
        insertion_time_ms_ms, metrics_ms.mae, metrics_ms.rmse, metrics_ms.maximum_absolute_error, metrics_ms.estimate_ms);
    printf("Count-Min: Insertion Time (ms): %.3f, MAE: %.3f, RMSE: %.3f, Max AE: %lld, Estimation Time (ms): %.3f\n",
        insertion_time_ms_cm, metrics_cm.mae, metrics_cm.rmse, metrics_cm.maximum_absolute_error, metrics_cm.estimate_ms);
    printf("Count-Min (Conservative): Insertion Time (ms): %.3f, MAE: %.3f, RMSE: %.3f, Max AE: %lld, Estimation Time (ms): %.3f\n",
        insertion_time_ms_cmu, metrics_cmu.mae, metrics_cmu.rmse, metrics_cmu.maximum_absolute_error, metrics_cmu.estimate_ms);
    printf("Count-Sketch: Insertion Time (ms): %.3f, MAE: %.3f, RMSE: %.3f, Max AE: %lld, Estimation Time (ms): %.3f\n",
        insertion_time_ms_cs, metrics_cs.mae, metrics_cs.rmse, metrics_cs.maximum_absolute_error, metrics_cs.estimate_ms);

    return 0;
}   