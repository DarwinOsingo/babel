#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <string>
#include <vector>
#include <unordered_map>

namespace textgen {

struct Configuration {
    // Core parameters
    int length = 60;
    int delay_ms = 100;
    
    // Filter parameters
    int min_words = 0;
    std::string contains_text = "";
    int max_gibberish = -1; // -1 means unlimited
    
    // Output parameters
    std::string save_file = "";
    bool save_overwrite = false;
    
    // Dictionary parameters
    std::string dictionary_file = "";
    
    // Generation parameters
    long long count = -1; // -1 means infinite
    int stats_interval = 1000;
    int threads = 1;
    std::string config_file = "";
    
    // Display parameters
    bool verbose = false;
    bool quiet = false;
    bool show_help = false;
    bool show_version = false;
};

class Config {
public:
    /// Parse command-line arguments
    static bool parse(int argc, char* argv[], Configuration& config, std::string& error);

    /// Load configuration from JSON file
    static bool loadFromFile(const std::string& filepath, Configuration& config, std::string& error);

    /// Validate entire configuration
    static bool validate(Configuration& config, std::string& error);

    /// Display help message
    static void displayHelp();

    /// Display version information
    static void displayVersion();

    /// Display current configuration (verbose mode)
    static void displayConfig(const Configuration& config);

private:
    /// Parse individual argument
    static bool parseArgument(const std::string& arg, const std::string& value,
                             Configuration& config, std::string& error);

    /// Validate specific parameters
    static bool validateParameters(Configuration& config, std::string& error);

    /// Simple JSON parser for config file
    static bool parseJsonConfigFile(const std::string& filepath, Configuration& config, std::string& error);
};

} // namespace textgen

#endif // CONFIG_HPP
