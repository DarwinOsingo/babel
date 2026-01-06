#include <iostream>
#include <cassert>
#include <sstream>

#include "../include/generator.hpp"
#include "../include/word_checker.hpp"
#include "../include/statistics.hpp"
#include "../include/utils.hpp"
#include "../include/config.hpp"

using namespace textgen;

// Simple assertion framework
void assert_equal(const std::string& actual, const std::string& expected, const std::string& test_name) {
    if (actual != expected) {
        std::cerr << "FAIL: " << test_name << "\n";
        std::cerr << "  Expected: " << expected << "\n";
        std::cerr << "  Actual: " << actual << "\n";
        exit(1);
    }
    std::cout << "PASS: " << test_name << "\n";
}

void assert_true(bool condition, const std::string& test_name) {
    if (!condition) {
        std::cerr << "FAIL: " << test_name << "\n";
        exit(1);
    }
    std::cout << "PASS: " << test_name << "\n";
}

void assert_false(bool condition, const std::string& test_name) {
    if (condition) {
        std::cerr << "FAIL: " << test_name << "\n";
        exit(1);
    }
    std::cout << "PASS: " << test_name << "\n";
}

// Test generator
void test_generator_basic() {
    TextGenerator gen(50);
    std::string result = gen.generate();
    
    assert_true(result.length() == 50, "Generator: Correct length");
    assert_true(!result.empty(), "Generator: Not empty");
}

void test_generator_different_lengths() {
    TextGenerator gen(10);
    std::string result1 = gen.generate();
    assert_true(result1.length() == 10, "Generator: Length 10");
    
    gen.setLength(100);
    std::string result2 = gen.generate();
    assert_true(result2.length() == 100, "Generator: Length 100");
}

void test_generator_charset() {
    TextGenerator gen(50, "abc");
    std::string result = gen.generate();
    
    for (char c : result) {
        assert_true(c == 'a' || c == 'b' || c == 'c', 
                   std::string("Generator: Valid charset char: ") + c);
    }
}

void test_generator_randomness() {
    TextGenerator gen(50);
    std::string result1 = gen.generate();
    std::string result2 = gen.generate();
    
    // Very unlikely to be identical (but technically possible)
    assert_false(result1 == result2, "Generator: Generates different strings");
}

// Test word checker
void test_word_checker_embedded() {
    WordChecker checker(true);
    assert_true(checker.countWords("the cat and dog") > 0, "WordChecker: Embedded dictionary has words");
    assert_true(checker.getDictionarySize() > 1000, "WordChecker: Dictionary size > 1000");
}

void test_word_checker_word_detection() {
    WordChecker checker(true);
    assert_true(checker.isWord("the"), "WordChecker: 'the' is word");
    assert_false(checker.isWord("xyzabc"), "WordChecker: 'xyzabc' not a word");
    assert_false(checker.isWord(""), "WordChecker: Empty string not a word");
}

void test_word_checker_count() {
    WordChecker checker(true);
    int count = checker.countWords("the dog and cat");
    assert_true(count >= 2, "WordChecker: Count recognizes multiple words");
}

void test_word_checker_extract() {
    WordChecker checker(true);
    auto words = checker.extractWords("the dog and cat");
    assert_true(words.size() >= 2, "WordChecker: Extract finds words");
}

void test_word_checker_contains() {
    WordChecker checker(true);
    assert_true(checker.containsAnyWord("the quick brown"), "WordChecker: Contains word");
    assert_false(checker.containsAnyWord("xyzqwerty"), "WordChecker: Doesn't contain words");
}

// Test string utilities
void test_string_to_lower() {
    std::string result = StringUtils::toLower("TeSt");
    assert_equal(result, "test", "StringUtils: toLower");
}

void test_string_trim() {
    std::string result = StringUtils::trim("  hello  ");
    assert_equal(result, "hello", "StringUtils: trim");
}

void test_string_split() {
    auto parts = StringUtils::split("one,two,three", ',');
    assert_true(parts.size() == 3, "StringUtils: split returns 3 parts");
    assert_equal(parts[0], "one", "StringUtils: split first part");
}

void test_string_is_whitespace() {
    assert_true(StringUtils::isWhitespace("   "), "StringUtils: isWhitespace true");
    assert_false(StringUtils::isWhitespace("  a  "), "StringUtils: isWhitespace false");
}

void test_consonant_run() {
    int run = StringUtils::countMaxConsonantRun("bcdfgh");
    assert_true(run > 2, "StringUtils: consonant run counting");
}

// Test validator
void test_validator_length() {
    std::string error;
    assert_true(Validator::validateLength(50, error), "Validator: Valid length");
    assert_false(Validator::validateLength(0, error), "Validator: Invalid length 0");
    assert_false(Validator::validateLength(10001, error), "Validator: Invalid length 10001");
}

void test_validator_delay() {
    std::string warning;
    assert_true(Validator::validateDelay(100, warning), "Validator: Valid delay");
    assert_false(Validator::validateDelay(-1, warning), "Validator: Invalid delay negative");
}

void test_validator_min_words() {
    std::string error;
    assert_true(Validator::validateMinWords(0, error), "Validator: Valid min-words 0");
    assert_true(Validator::validateMinWords(5, error), "Validator: Valid min-words 5");
    assert_false(Validator::validateMinWords(-1, error), "Validator: Invalid min-words negative");
}

void test_validator_threads() {
    std::string error;
    assert_true(Validator::validateThreadCount(1, error), "Validator: Valid threads 1");
    assert_true(Validator::validateThreadCount(16, error), "Validator: Valid threads 16");
    assert_false(Validator::validateThreadCount(0, error), "Validator: Invalid threads 0");
    assert_false(Validator::validateThreadCount(17, error), "Validator: Invalid threads 17");
}

// Test statistics
void test_statistics_counters() {
    Statistics stats;
    assert_true(stats.getTotal() == 0, "Statistics: Initial total is 0");
    
    stats.incrementTotal();
    assert_true(stats.getTotal() == 1, "Statistics: Increment total");
    
    stats.incrementInteresting();
    assert_true(stats.getInteresting() == 1, "Statistics: Increment interesting");
}

void test_statistics_percentage() {
    Statistics stats;
    for (int i = 0; i < 100; ++i) {
        stats.incrementTotal();
    }
    for (int i = 0; i < 25; ++i) {
        stats.incrementInteresting();
    }
    
    double percent = stats.getInterestingPercentage();
    assert_true(percent > 24 && percent < 26, "Statistics: Correct percentage");
}

void test_statistics_rate() {
    Statistics stats;
    for (int i = 0; i < 10; ++i) {
        stats.incrementTotal();
    }
    
    double rate = stats.getRate();
    assert_true(rate >= 0, "Statistics: Rate is non-negative");
}

// Test format utilities
void test_format_number() {
    std::string result = FormatUtils::formatNumber(1234567);
    assert_equal(result, "1,234,567", "FormatUtils: formatNumber");
}

void test_format_duration() {
    auto duration = std::chrono::milliseconds(3000);
    std::string result = FormatUtils::formatDuration(duration);
    assert_true(result.find("3") != std::string::npos, "FormatUtils: formatDuration contains 3");
}

void test_format_rate() {
    std::string result = FormatUtils::formatRate(1234.5);
    assert_true(result.find("/sec") != std::string::npos, "FormatUtils: formatRate");
}

void test_create_separator() {
    std::string result = FormatUtils::createSeparator(10);
    assert_true(result.length() == 10, "FormatUtils: createSeparator length");
}

// Main test runner
int main() {
    std::cout << "\n=== Running TextGen Tests ===\n\n";
    
    std::cout << "--- Generator Tests ---\n";
    test_generator_basic();
    test_generator_different_lengths();
    test_generator_charset();
    test_generator_randomness();
    
    std::cout << "\n--- WordChecker Tests ---\n";
    test_word_checker_embedded();
    test_word_checker_word_detection();
    test_word_checker_count();
    test_word_checker_extract();
    test_word_checker_contains();
    
    std::cout << "\n--- StringUtils Tests ---\n";
    test_string_to_lower();
    test_string_trim();
    test_string_split();
    test_string_is_whitespace();
    test_consonant_run();
    
    std::cout << "\n--- Validator Tests ---\n";
    test_validator_length();
    test_validator_delay();
    test_validator_min_words();
    test_validator_threads();
    
    std::cout << "\n--- Statistics Tests ---\n";
    test_statistics_counters();
    test_statistics_percentage();
    test_statistics_rate();
    
    std::cout << "\n--- FormatUtils Tests ---\n";
    test_format_number();
    test_format_duration();
    test_format_rate();
    test_create_separator();
    
    std::cout << "\n=== All Tests Passed! ===\n\n";
    return 0;
}
