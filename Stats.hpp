#ifndef STATS_HPP
#define STATS_HPP

#include <algorithm>
#include <cstdint>
#include <mutex>

struct TimingStats {
    std::uint64_t count = 0;
    double total_ns = 0.0;
    double minimum_ns = 0.0;
    double maximum_ns = 0.0;
    double mean_ns = 0.0;
    double m2_ns = 0.0;

    void add(double duration_ns);
    double average_ns() const;
    double variance_ns() const;
};

class Stats {
private:
    mutable std::mutex mutex;

    TimingStats total_delay_stats;
    TimingStats decypher_delay_stats;
    TimingStats insertion_delay_stats;

public:
    void add_total_delay(double nanoseconds);
    void add_decypher_delay(double nanoseconds);
    void add_insertion_delay(double nanoseconds);

    TimingStats total_delay() const;
    TimingStats decypher_delay() const;
    TimingStats insertion_delay() const;

    void printStats() const;
};

#endif