#include "Stats.hpp"

#include <iostream>

void TimingStats::add(double duration_ns) {
    ++count;
    total_ns += duration_ns;

    if (count == 1) {
        minimum_ns = duration_ns;
        maximum_ns = duration_ns;
    } else {
        minimum_ns = std::min(minimum_ns, duration_ns);
        maximum_ns = std::max(maximum_ns, duration_ns);
    }

    const double difference = duration_ns - mean_ns;
    mean_ns += difference / static_cast<double>(count);
    m2_ns += difference * (duration_ns - mean_ns);
}

double TimingStats::average_ns() const {
    return count == 0 ? 0.0 : mean_ns;
}

double TimingStats::variance_ns() const {
    return count < 2 ? 0.0 : m2_ns / (count - 1);
}

void Stats::add_total_delay(double nanoseconds) {
    std::lock_guard lock(mutex);
    total_delay_stats.add(nanoseconds);
}

void Stats::add_decypher_delay(double nanoseconds) {
    std::lock_guard lock(mutex);
    decypher_delay_stats.add(nanoseconds);
}

void Stats::add_insertion_delay(double nanoseconds) {
    std::lock_guard lock(mutex);
    insertion_delay_stats.add(nanoseconds);
}

TimingStats Stats::total_delay() const {
    std::lock_guard lock(mutex);
    return total_delay_stats;
}

TimingStats Stats::decypher_delay() const {
    std::lock_guard lock(mutex);
    return decypher_delay_stats;
}

TimingStats Stats::insertion_delay() const {
    std::lock_guard lock(mutex);
    return insertion_delay_stats;
}

void Stats::printStats() const {
    std::lock_guard lock(mutex);

    std::cout << "Total Delay Stats:\n";
    std::cout << "Count: " << total_delay_stats.count << "\n";
    std::cout << "Total (ms): " << total_delay_stats.total_ns * 1e-6 << "\n";
    std::cout << "Min (ms): " << total_delay_stats.minimum_ns * 1e-6 << "\n";
    std::cout << "Max (ms): " << total_delay_stats.maximum_ns * 1e-6 << "\n";
    std::cout << "Mean (ms): " << total_delay_stats.mean_ns * 1e-6 << "\n";
    std::cout << "Variance (ms^2): " << total_delay_stats.variance_ns() * 1e-12 << "\n\n";

    std::cout << "Decypher Delay Stats:\n";
    std::cout << "Count: " << decypher_delay_stats.count << "\n";
    std::cout << "Total (ms): " << decypher_delay_stats.total_ns * 1e-6 << "\n";
    std::cout << "Min (ms): " << decypher_delay_stats.minimum_ns * 1e-6 << "\n";
    std::cout << "Max (ms): " << decypher_delay_stats.maximum_ns * 1e-6 << "\n";
    std::cout << "Mean (ms): " << decypher_delay_stats.mean_ns * 1e-6 << "\n";
    std::cout << "Variance (ms^2): " << decypher_delay_stats.variance_ns() * 1e-12 << "\n\n";

    std::cout << "Insertion Delay Stats:\n";
    std::cout << "Count: " << insertion_delay_stats.count << "\n";
    std::cout << "Total (ms): " << insertion_delay_stats.total_ns * 1e-6 << "\n";
    std::cout << "Min (ms): " << insertion_delay_stats.minimum_ns * 1e-6 << "\n";
    std::cout << "Max (ms): " << insertion_delay_stats.maximum_ns * 1e-6 << "\n";
    std::cout << "Mean (ms): " << insertion_delay_stats.mean_ns * 1e-6 << "\n";
    std::cout << "Variance (ms^2): " << insertion_delay_stats.variance_ns() * 1e-12 << "\n\n";
}