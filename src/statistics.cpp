#include "statistics.hpp"
#include "utils.hpp"
#include <iostream>
#include <iomanip>

namespace textgen {

Statistics::Statistics() : start_time_(std::chrono::steady_clock::now()) {
}

void Statistics::incrementTotal() {
    total_generated_++;
}

void Statistics::incrementInteresting() {
    interesting_found_++;
}

long long Statistics::getTotal() const {
    return total_generated_.load();
}

long long Statistics::getInteresting() const {
    return interesting_found_.load();
}

double Statistics::getRate() const {
    return calculateRate();
}

std::chrono::milliseconds Statistics::getElapsedTime() const {
    auto now = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(now - start_time_);
}

void Statistics::display() const {
    long long total = getTotal();
    long long interesting = getInteresting();
    auto elapsed = getElapsedTime();
    double rate = getRate();
    
    std::cout << "\n" << FormatUtils::createSeparator(60) << "\n";
    std::cout << "Statistics:\n";
    std::cout << "  Generated: " << FormatUtils::formatNumber(total) << " strings\n";
    std::cout << "  Rate: " << FormatUtils::formatRate(rate) << "\n";
    std::cout << "  Interesting: " << FormatUtils::formatNumber(interesting);
    
    if (total > 0) {
        std::cout << " (" << std::fixed << std::setprecision(2) << getInterestingPercentage() << "%)";
    }
    std::cout << "\n";
    
    std::cout << "  Runtime: " << FormatUtils::formatDuration(elapsed) << "\n";
    std::cout << FormatUtils::createSeparator(60) << "\n\n";
}

void Statistics::reset() {
    total_generated_ = 0;
    interesting_found_ = 0;
    start_time_ = std::chrono::steady_clock::now();
}

double Statistics::getInterestingPercentage() const {
    long long total = getTotal();
    if (total == 0) return 0.0;
    return (static_cast<double>(getInteresting()) / total) * 100.0;
}

double Statistics::calculateRate() const {
    auto elapsed_ms = getElapsedTime().count();
    if (elapsed_ms == 0) return 0.0;
    
    long long total = getTotal();
    double elapsed_seconds = elapsed_ms / 1000.0;
    return total / elapsed_seconds;
}

} // namespace textgen
