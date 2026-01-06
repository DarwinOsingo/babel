#ifndef STATISTICS_HPP
#define STATISTICS_HPP

#include <atomic>
#include <chrono>
#include <string>
#include <vector>
#include <mutex>

namespace textgen {

class Statistics {
public:
    /// Constructor
    Statistics();

    /// Increment total strings generated
    void incrementTotal();

    /// Increment interesting strings found
    void incrementInteresting();

    /// Get total strings generated
    long long getTotal() const;

    /// Get interesting strings count
    long long getInteresting() const;

    /// Get generation rate (strings per second)
    double getRate() const;

    /// Get running time since creation
    std::chrono::milliseconds getElapsedTime() const;

    /// Display statistics
    void display() const;

    /// Reset all counters
    void reset();

    /// Get percentage of interesting strings
    double getInterestingPercentage() const;

private:
    std::atomic<long long> total_generated_{0};
    std::atomic<long long> interesting_found_{0};
    std::chrono::steady_clock::time_point start_time_;

    /// Calculate rolling average rate
    double calculateRate() const;
};

} // namespace textgen

#endif // STATISTICS_HPP
