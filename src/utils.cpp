#include "utils.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <sys/stat.h>
#include <iomanip>
#include <cmath>

namespace textgen {

// Color definitions
const std::string Colors::RESET = "\033[0m";
const std::string Colors::BOLD = "\033[1m";
const std::string Colors::CYAN = "\033[36m";
const std::string Colors::GREEN = "\033[32m";
const std::string Colors::YELLOW = "\033[33m";
const std::string Colors::RED = "\033[31m";
const std::string Colors::GRAY = "\033[90m";

// Validator implementation
bool Validator::validateLength(int length, std::string& error) {
    if (length < 1 || length > 10000) {
        error = "String length must be between 1 and 10000 characters";
        return false;
    }
    return true;
}

bool Validator::validateDelay(int delay, std::string& warning) {
    if (delay < 0 || delay > 60000) {
        warning = "Delay should be between 0-60000 ms, using default (100ms)";
        return false;
    }
    return true;
}

bool Validator::validateMinWords(int min_words, std::string& error) {
    if (min_words < 0) {
        error = "Min words must be non-negative";
        return false;
    }
    return true;
}

bool Validator::validateMaxGibberish(int max_gibberish, std::string& error) {
    if (max_gibberish <= 0) {
        error = "Max gibberish must be positive";
        return false;
    }
    return true;
}

bool Validator::validateThreadCount(int threads, std::string& error) {
    if (threads < 1 || threads > 16) {
        error = "Thread count must be between 1 and 16";
        return false;
    }
    return true;
}

bool Validator::validateStatsInterval(int interval, std::string& error) {
    if (interval <= 0) {
        error = "Stats interval must be positive";
        return false;
    }
    return true;
}

bool Validator::isFileWritable(const std::string& path, bool /* check_exists */) {
    // Check directory exists or can be created
    size_t last_slash = path.find_last_of("/\\");
    std::string dir = (last_slash == std::string::npos) ? "." : path.substr(0, last_slash);
    
    struct stat buffer;
    if (stat(dir.c_str(), &buffer) == 0) {
        // Directory exists, check if writable
        return (buffer.st_mode & S_IWUSR) != 0;
    }
    
    // Directory doesn't exist, but parent might be writable
    return true;
}

bool Validator::fileExists(const std::string& path) {
    struct stat buffer;
    return stat(path.c_str(), &buffer) == 0;
}

// StringUtils implementation
std::string StringUtils::toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                  [](unsigned char c) { return std::tolower(c); });
    return result;
}

std::string StringUtils::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r\f\v");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r\f\v");
    return str.substr(start, (end - start + 1));
}

std::vector<std::string> StringUtils::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    
    while (std::getline(ss, token, delimiter)) {
        if (!token.empty()) {
            tokens.push_back(token);
        }
    }
    return tokens;
}

bool StringUtils::isWhitespace(const std::string& str) {
    return str.find_first_not_of(" \t\n\r\f\v") == std::string::npos;
}

int StringUtils::countMaxConsonantRun(const std::string& str) {
    const std::string vowels = "aeiou";
    int max_run = 0;
    int current_run = 0;
    
    for (char c : str) {
        if (std::isalpha(c) && vowels.find(std::tolower(c)) == std::string::npos) {
            current_run++;
            max_run = std::max(max_run, current_run);
        } else {
            current_run = 0;
        }
    }
    return max_run;
}

std::vector<std::pair<size_t, size_t>> StringUtils::extractWordBoundaries(const std::string& str) {
    std::vector<std::pair<size_t, size_t>> boundaries;
    size_t start = std::string::npos;
    
    for (size_t i = 0; i < str.length(); ++i) {
        if (std::isalpha(str[i])) {
            if (start == std::string::npos) {
                start = i;
            }
        } else {
            if (start != std::string::npos) {
                boundaries.push_back({start, i});
                start = std::string::npos;
            }
        }
    }
    
    if (start != std::string::npos) {
        boundaries.push_back({start, str.length()});
    }
    
    return boundaries;
}

// FormatUtils implementation
std::string FormatUtils::formatDuration(std::chrono::milliseconds ms) {
    auto total_seconds = ms.count() / 1000;
    auto minutes = total_seconds / 60;
    auto seconds = total_seconds % 60;
    auto milliseconds = ms.count() % 1000;
    
    std::stringstream ss;
    if (minutes > 0) {
        ss << minutes << "m " << seconds << "s";
    } else if (seconds > 0) {
        ss << seconds << "." << std::setfill('0') << std::setw(2) << (milliseconds / 10) << "s";
    } else {
        ss << milliseconds << "ms";
    }
    return ss.str();
}

std::string FormatUtils::formatNumber(long long num) {
    if (num < 1000) {
        return std::to_string(num);
    }
    
    std::stringstream ss;
    std::string num_str = std::to_string(num);
    
    int count = 0;
    for (int i = num_str.length() - 1; i >= 0; --i) {
        if (count > 0 && count % 3 == 0) {
            ss << ",";
        }
        ss << num_str[i];
        count++;
    }
    
    std::string result = ss.str();
    std::reverse(result.begin(), result.end());
    return result;
}

std::string FormatUtils::formatRate(double rate) {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(0) << rate << "/sec";
    return ss.str();
}

std::string FormatUtils::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

std::string FormatUtils::createSeparator(int width) {
    return std::string(width, '-');
}

} // namespace textgen
