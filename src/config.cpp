#include "config.hpp"
#include "utils.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

namespace textgen {

bool Config::parse(int argc, char* argv[], Configuration& config, std::string& error) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        std::string value = "";
        
        // Check for --key=value format
        size_t eq_pos = arg.find('=');
        if (eq_pos != std::string::npos) {
            value = arg.substr(eq_pos + 1);
            arg = arg.substr(0, eq_pos);
        } else if (i + 1 < argc && argv[i + 1][0] != '-') {
            // Next argument doesn't start with '-', so it's a value
            value = argv[++i];
        }
        
        if (!parseArgument(arg, value, config, error)) {
            return false;
        }
    }
    
    // If config file is specified, load it (command-line args override)
    if (!config.config_file.empty()) {
        Configuration file_config = config;
        if (!loadFromFile(config.config_file, file_config, error)) {
            return false;
        }
        // Command-line args override file config
        // This is handled by parseArgument being called first
    }
    
    return validate(config, error);
}

bool Config::parseArgument(const std::string& arg, const std::string& value,
                          Configuration& config, std::string& error) {
    
    if (arg == "--help" || arg == "-h") {
        config.show_help = true;
        return true;
    }
    
    if (arg == "--version" || arg == "-v") {
        config.show_version = true;
        return true;
    }
    
    if (arg == "--verbose") {
        config.verbose = true;
        return true;
    }
    
    if (arg == "--quiet" || arg == "-q") {
        config.quiet = true;
        return true;
    }
    
    if (arg == "--save-overwrite") {
        config.save_overwrite = true;
        return true;
    }
    
    // Arguments that require values
    if (value.empty() && arg != "--save-overwrite" && arg != "--verbose" && 
        arg != "--quiet" && arg != "--help" && arg != "--version") {
        error = "Option " + arg + " requires a value";
        return false;
    }
    
    if (arg == "--length") {
        try {
            config.length = std::stoi(value);
        } catch (...) {
            error = "Invalid length: " + value;
            return false;
        }
    } else if (arg == "--delay") {
        try {
            config.delay_ms = std::stoi(value);
        } catch (...) {
            error = "Invalid delay: " + value;
            return false;
        }
    } else if (arg == "--min-words") {
        try {
            config.min_words = std::stoi(value);
        } catch (...) {
            error = "Invalid min-words: " + value;
            return false;
        }
    } else if (arg == "--contains") {
        config.contains_text = value;
    } else if (arg == "--max-gibberish") {
        try {
            config.max_gibberish = std::stoi(value);
        } catch (...) {
            error = "Invalid max-gibberish: " + value;
            return false;
        }
    } else if (arg == "--save") {
        config.save_file = value;
        config.save_overwrite = false;
    } else if (arg == "--dictionary") {
        config.dictionary_file = value;
    } else if (arg == "--count") {
        try {
            config.count = std::stoll(value);
        } catch (...) {
            error = "Invalid count: " + value;
            return false;
        }
    } else if (arg == "--stats-interval") {
        try {
            config.stats_interval = std::stoi(value);
        } catch (...) {
            error = "Invalid stats-interval: " + value;
            return false;
        }
    } else if (arg == "--threads") {
        try {
            config.threads = std::stoi(value);
        } catch (...) {
            error = "Invalid threads: " + value;
            return false;
        }
    } else if (arg == "--config") {
        config.config_file = value;
    } else {
        error = "Unknown option: " + arg;
        return false;
    }
    
    return true;
}

bool Config::loadFromFile(const std::string& filepath, Configuration& config, std::string& error) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        error = "Cannot open config file: " + filepath;
        return false;
    }
    
    return parseJsonConfigFile(filepath, config, error);
}

bool Config::validate(Configuration& config, std::string& error) {
    // Validate length
    if (!Validator::validateLength(config.length, error)) {
        return false;
    }
    
    // Validate delay (warning only)
    std::string warning;
    if (!Validator::validateDelay(config.delay_ms, warning)) {
        std::cerr << "Warning: " << warning << "\n";
        config.delay_ms = 100;
    }
    
    // Validate min-words
    if (!Validator::validateMinWords(config.min_words, error)) {
        return false;
    }
    
    // Validate max-gibberish (if specified)
    if (config.max_gibberish > 0) {
        if (!Validator::validateMaxGibberish(config.max_gibberish, error)) {
            return false;
        }
    }
    
    // Validate threads
    if (!Validator::validateThreadCount(config.threads, error)) {
        return false;
    }
    
    // Validate stats-interval
    if (!Validator::validateStatsInterval(config.stats_interval, error)) {
        return false;
    }
    
    // Check save file permissions
    if (!config.save_file.empty()) {
        if (!Validator::isFileWritable(config.save_file)) {
            error = "Cannot write to save file: " + config.save_file;
            return false;
        }
    }
    
    // Check dictionary file exists (if specified)
    if (!config.dictionary_file.empty()) {
        if (!Validator::fileExists(config.dictionary_file)) {
            error = "Dictionary file not found: " + config.dictionary_file;
            return false;
        }
    }
    
    return true;
}

void Config::displayHelp() {
    std::cout << "TextGen v1.0 - Random Text Generator (Library of Babel Lite)\n\n";
    std::cout << "Usage: textgen [OPTIONS]\n\n";
    std::cout << "Options:\n";
    std::cout << "  --length N              String length (default: 60, min: 1, max: 10000)\n";
    std::cout << "  --delay MS              Delay between generations in ms (default: 100, min: 0)\n";
    std::cout << "  --min-words N           Only show strings with N+ words (default: 0)\n";
    std::cout << "  --contains \"text\"       Only show strings containing substring\n";
    std::cout << "  --max-gibberish N       Max consecutive consonants (default: unlimited)\n";
    std::cout << "  --save FILE             Save interesting strings to file (append mode)\n";
    std::cout << "  --save-overwrite        Overwrite save file instead of appending\n";
    std::cout << "  --dictionary FILE       Load custom word list (one word per line)\n";
    std::cout << "  --count N               Generate N strings then exit (default: infinite)\n";
    std::cout << "  --stats-interval N      Show statistics every N strings (default: 1000)\n";
    std::cout << "  --threads N             Number of generation threads (default: 1, max: 16)\n";
    std::cout << "  --config FILE           Load configuration from JSON file\n";
    std::cout << "  --verbose               Show detailed debug information\n";
    std::cout << "  --quiet, -q             Suppress normal output, only show matching strings\n";
    std::cout << "  --help, -h              Show this help message\n";
    std::cout << "  --version, -v           Show version information\n\n";
    std::cout << "Examples:\n";
    std::cout << "  textgen --length 80 --min-words 2 --save output.txt\n";
    std::cout << "  textgen --contains \"the\" --threads 4 --count 10000\n";
    std::cout << "  textgen --config config.json --verbose\n";
}

void Config::displayVersion() {
    std::cout << "TextGen v1.0\n";
    std::cout << "Random Text Generator - Library of Babel Lite\n";
    std::cout << "Compiled with C++17\n";
}

void Config::displayConfig(const Configuration& config) {
    std::cout << "\n=== Configuration ===\n";
    std::cout << "Length: " << config.length << "\n";
    std::cout << "Delay: " << config.delay_ms << "ms\n";
    std::cout << "Min words: " << config.min_words << "\n";
    if (!config.contains_text.empty()) {
        std::cout << "Contains: \"" << config.contains_text << "\"\n";
    }
    if (config.max_gibberish > 0) {
        std::cout << "Max gibberish: " << config.max_gibberish << "\n";
    }
    if (!config.save_file.empty()) {
        std::cout << "Save file: " << config.save_file << " (" 
                 << (config.save_overwrite ? "overwrite" : "append") << ")\n";
    }
    if (!config.dictionary_file.empty()) {
        std::cout << "Dictionary: " << config.dictionary_file << "\n";
    }
    if (config.count > 0) {
        std::cout << "Count: " << config.count << "\n";
    }
    std::cout << "Stats interval: " << config.stats_interval << "\n";
    std::cout << "Threads: " << config.threads << "\n";
    std::cout << "====================\n\n";
}

bool Config::parseJsonConfigFile(const std::string& filepath, Configuration& config, std::string& error) {
    // Simple JSON parser for basic configuration
    std::ifstream file(filepath);
    if (!file.is_open()) {
        error = "Cannot open config file: " + filepath;
        return false;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        // Skip whitespace and comments
        std::string trimmed = StringUtils::trim(line);
        if (trimmed.empty() || trimmed[0] == '#' || trimmed[0] == '/') {
            continue;
        }
        
        // Look for "key": value patterns
        size_t colon_pos = trimmed.find(':');
        if (colon_pos == std::string::npos) {
            continue;
        }
        
        std::string key = StringUtils::trim(trimmed.substr(0, colon_pos));
        std::string value = StringUtils::trim(trimmed.substr(colon_pos + 1));
        
        // Remove quotes and trailing comma
        key.erase(std::remove(key.begin(), key.end(), '"'), key.end());
        if (!value.empty() && value.back() == ',') {
            value.pop_back();
        }
        value.erase(std::remove(value.begin(), value.end(), '"'), value.end());
        value = StringUtils::trim(value);
        
        // Parse key-value pairs
        if (key == "length") {
            try {
                config.length = std::stoi(value);
            } catch (...) {}
        } else if (key == "delay" || key == "delay_ms") {
            try {
                config.delay_ms = std::stoi(value);
            } catch (...) {}
        } else if (key == "min_words") {
            try {
                config.min_words = std::stoi(value);
            } catch (...) {}
        } else if (key == "contains") {
            config.contains_text = value;
        } else if (key == "max_gibberish") {
            try {
                config.max_gibberish = std::stoi(value);
            } catch (...) {}
        } else if (key == "save") {
            config.save_file = value;
        } else if (key == "save_overwrite") {
            config.save_overwrite = (value == "true");
        } else if (key == "dictionary") {
            config.dictionary_file = value;
        } else if (key == "count") {
            try {
                config.count = std::stoll(value);
            } catch (...) {}
        } else if (key == "stats_interval") {
            try {
                config.stats_interval = std::stoi(value);
            } catch (...) {}
        } else if (key == "threads") {
            try {
                config.threads = std::stoi(value);
            } catch (...) {}
        } else if (key == "verbose") {
            config.verbose = (value == "true");
        } else if (key == "quiet") {
            config.quiet = (value == "true");
        }
    }
    
    file.close();
    return true;
}

} // namespace textgen
