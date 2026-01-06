#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include <csignal>
#include <iomanip>
#include <chrono>
#include <string>
#include <algorithm>

#include "generator.hpp"
#include "word_checker.hpp"
#include "statistics.hpp"
#include "config.hpp"
#include "output_writer.hpp"
#include "utils.hpp"

namespace textgen {

// Global flag for graceful shutdown
std::atomic<bool> should_shutdown{false};

// Signal handler for Ctrl+C
void signal_handler(int signum) {
    if (signum == SIGINT) {
        std::cerr << "\n" << Colors::YELLOW << "Shutting down gracefully..." << Colors::RESET << "\n";
        should_shutdown = true;
    }
}

// Check if string passes all filters
bool passesFilters(const std::string& text, const Configuration& config, const WordChecker& checker) {
    // Check min-words filter
    if (config.min_words > 0) {
        if (checker.countWords(text) < config.min_words) {
            return false;
        }
    }
    
    // Check contains substring filter
    if (!config.contains_text.empty()) {
        std::string lower_text = StringUtils::toLower(text);
        std::string lower_search = StringUtils::toLower(config.contains_text);
        if (lower_text.find(lower_search) == std::string::npos) {
            return false;
        }
    }
    
    // Check max-gibberish filter
    if (config.max_gibberish > 0) {
        int consonant_run = StringUtils::countMaxConsonantRun(text);
        if (consonant_run > config.max_gibberish) {
            return false;
        }
    }
    
    return true;
}

// Format output line
std::string formatOutput(long long generation_count, const std::string& text, 
                         const WordChecker& checker, bool show_words = true) {
    std::stringstream ss;
    ss << "[#" << std::setfill('0') << std::setw(5) << (generation_count % 100000) << "] ";
    ss << text;
    
    if (show_words && generation_count % 1000 == 0) {
        ss << "\n          └─ Words: " << checker.countWords(text);
    }
    
    return ss.str();
}

// Generation worker thread
void generationWorker(const Configuration& config, const WordChecker& checker,
                     Statistics& stats, OutputWriter& writer, 
                     long long& shared_count, std::mutex& count_mutex) {
    
    TextGenerator gen(config.length);
    long long local_count = 0;
    
    while (!should_shutdown) {
        // Check if we've reached the target count
        if (config.count > 0) {
            {
                std::lock_guard<std::mutex> lock(count_mutex);
                if (shared_count >= config.count) {
                    break;
                }
            }
        }
        
        // Generate a string
        std::string generated = gen.generate();
        
        // Increment counters
        stats.incrementTotal();
        
        // Check filters
        if (passesFilters(generated, config, checker)) {
            stats.incrementInteresting();
            
            // Display output
            if (!config.quiet) {
                std::string output = formatOutput(stats.getTotal(), generated, checker);
                std::cout << output << "\n";
            }
            
            // Save if configured
            if (!config.save_file.empty()) {
                std::stringstream ss;
                ss << "[" << FormatUtils::getCurrentTimestamp() << "] ";
                ss << "[#" << stats.getTotal() << "] ";
                ss << "[words:" << checker.countWords(generated) << "] ";
                ss << generated;
                
                writer.write(ss.str());
            }
            
            // Update shared count
            {
                std::lock_guard<std::mutex> lock(count_mutex);
                shared_count++;
                local_count++;
            }
        }
        
        // Check stats interval
        if (config.stats_interval > 0 && stats.getTotal() % config.stats_interval == 0) {
            if (!config.quiet) {
                stats.display();
            }
        }
        
        // Sleep for configured delay
        if (config.delay_ms > 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(config.delay_ms));
        }
    }
    
    if (config.verbose) {
        std::cerr << "Worker thread terminating. Generated: " << local_count << " interesting strings\n";
    }
}

// Main application
int main(int argc, char* argv[]) {
    // Setup signal handler
    std::signal(SIGINT, signal_handler);
    
    // Parse configuration
    Configuration config;
    std::string error;
    
    if (!Config::parse(argc, argv, config, error)) {
        std::cerr << Colors::RED << "Error: " << error << Colors::RESET << "\n";
        return 1;
    }
    
    // Handle help and version
    if (config.show_help) {
        Config::displayHelp();
        return 0;
    }
    
    if (config.show_version) {
        Config::displayVersion();
        return 0;
    }
    
    // Display header
    std::cout << Colors::CYAN << Colors::BOLD 
              << "TextGen v1.0 - Initialized\n" << Colors::RESET;
    
    // Initialize dictionary
    WordChecker checker(true); // Load embedded by default
    if (!config.dictionary_file.empty()) {
        if (!checker.loadDictionary(config.dictionary_file)) {
            std::cerr << Colors::RED << "Error: Cannot load dictionary from " 
                     << config.dictionary_file << Colors::RESET << "\n";
            return 1;
        }
    }
    
    std::cout << "Dictionary: " << FormatUtils::formatNumber(checker.getDictionarySize()) 
              << " words loaded\n";
    
    // Display configuration
    if (config.verbose) {
        Config::displayConfig(config);
    }
    
    // Setup output writer
    OutputWriter writer(config.save_file, !config.save_overwrite, config.verbose);
    if (!config.save_file.empty() && !writer.isOpen()) {
        std::cerr << Colors::RED << "Error: Cannot open save file: " 
                 << config.save_file << Colors::RESET << "\n";
        return 1;
    }
    
    // Display filter information
    if (config.min_words > 0 || !config.contains_text.empty() || config.max_gibberish > 0) {
        std::cout << Colors::YELLOW << "Filters: ";
        if (config.min_words > 0) {
            std::cout << "min-words=" << config.min_words << " ";
        }
        if (!config.contains_text.empty()) {
            std::cout << "contains=\"" << config.contains_text << "\" ";
        }
        if (config.max_gibberish > 0) {
            std::cout << "max-gibberish=" << config.max_gibberish;
        }
        std::cout << Colors::RESET << "\n";
    }
    
    if (!config.save_file.empty()) {
        std::cout << "Saving to: " << config.save_file 
                 << " (" << (config.save_overwrite ? "overwrite" : "append") << " mode)\n";
    }
    
    std::cout << "Threads: " << config.threads << " | Length: " << config.length 
              << " chars\n";
    
    std::cout << "Press " << Colors::BOLD << "Ctrl+C" << Colors::RESET 
              << " to stop gracefully\n";
    std::cout << FormatUtils::createSeparator(60) << "\n\n";
    
    // Initialize statistics
    Statistics stats;
    
    // Create generation threads
    std::vector<std::thread> threads;
    long long shared_count = 0;
    std::mutex count_mutex;
    
    auto start_time = std::chrono::steady_clock::now();
    
    for (int i = 0; i < config.threads; ++i) {
        threads.emplace_back(generationWorker, std::cref(config), std::cref(checker),
                            std::ref(stats), std::ref(writer), std::ref(shared_count),
                            std::ref(count_mutex));
    }
    
    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }
    
    // Final statistics
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - start_time
    );
    
    std::cout << "\n" << FormatUtils::createSeparator(60) << "\n";
    std::cout << Colors::GREEN << Colors::BOLD << "Final Statistics:" << Colors::RESET << "\n";
    std::cout << "Total Generated: " << FormatUtils::formatNumber(stats.getTotal()) << " strings\n";
    std::cout << "Interesting Found: " << FormatUtils::formatNumber(stats.getInteresting());
    
    if (stats.getTotal() > 0) {
        std::cout << " (" << std::fixed << std::setprecision(2) 
                 << stats.getInterestingPercentage() << "%)";
    }
    std::cout << "\n";
    
    std::cout << "Total Runtime: " << FormatUtils::formatDuration(elapsed) << "\n";
    
    if (stats.getTotal() > 0) {
        double rate = static_cast<double>(stats.getTotal()) / (elapsed.count() / 1000.0);
        std::cout << "Average Rate: " << FormatUtils::formatRate(rate) << "\n";
    }
    
    if (!config.save_file.empty()) {
        std::cout << "Saved to: " << config.save_file << "\n";
    }
    
    std::cout << FormatUtils::createSeparator(60) << "\n";
    
    // Flush and close output writer
    writer.flush();
    writer.close();
    
    return 0;
}

} // namespace textgen

// Entry point
int main(int argc, char* argv[]) {
    return textgen::main(argc, argv);
}
