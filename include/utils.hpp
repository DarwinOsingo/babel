#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>
#include <vector>
#include <chrono>
#include <sstream>

namespace textgen {

// Color codes for terminal output
class Colors {
public:
    static const std::string RESET;
    static const std::string BOLD;
    static const std::string CYAN;
    static const std::string GREEN;
    static const std::string YELLOW;
    static const std::string RED;
    static const std::string GRAY;
};

// Validation functions
class Validator {
public:
    /// Validate string length (1-10000)
    static bool validateLength(int length, std::string& error);

    /// Validate delay in milliseconds (0-60000)
    static bool validateDelay(int delay, std::string& warning);

    /// Validate min-words parameter (non-negative)
    static bool validateMinWords(int min_words, std::string& error);

    /// Validate max-gibberish parameter (positive)
    static bool validateMaxGibberish(int max_gibberish, std::string& error);

    /// Validate thread count (1-16)
    static bool validateThreadCount(int threads, std::string& error);

    /// Validate stats interval (positive)
    static bool validateStatsInterval(int interval, std::string& error);

    /// Check if file path is writable
    static bool isFileWritable(const std::string& path, bool check_exists = false);

    /// Check if file path exists and is readable
    static bool fileExists(const std::string& path);
};

// String utility functions
class StringUtils {
public:
    /// Convert string to lowercase
    static std::string toLower(const std::string& str);

    /// Trim whitespace from both ends
    static std::string trim(const std::string& str);

    /// Split string by delimiter
    static std::vector<std::string> split(const std::string& str, char delimiter);

    /// Check if string contains only whitespace
    static bool isWhitespace(const std::string& str);

    /// Count consecutive non-space characters without vowels
    static int countMaxConsonantRun(const std::string& str);

    /// Extract substring indices that are words
    static std::vector<std::pair<size_t, size_t>> extractWordBoundaries(const std::string& str);
};

// Time/format utilities
class FormatUtils {
public:
    /// Format time duration as readable string (e.g., "1m 3s")
    static std::string formatDuration(std::chrono::milliseconds ms);

    /// Format large numbers with commas (e.g., "1,234,567")
    static std::string formatNumber(long long num);

    /// Format rate as strings per second
    static std::string formatRate(double rate);

    /// Get current timestamp as string
    static std::string getCurrentTimestamp();

    /// Create formatted separator line
    static std::string createSeparator(int width = 60);
};

} // namespace textgen

#endif // UTILS_HPP
