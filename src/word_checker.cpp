#include "word_checker.hpp"
#include "default_words.hpp"
#include "utils.hpp"
#include <fstream>
#include <algorithm>
#include <cctype>

namespace textgen {

WordChecker::WordChecker(bool use_embedded) {
    if (use_embedded) {
        loadDefaultDictionary();
    }
}

bool WordChecker::loadDictionary(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        return false;
    }
    
    dictionary_.clear();
    std::string line;
    
    while (std::getline(file, line)) {
        // Skip comments and empty lines
        if (line.empty() || line[0] == '#') {
            continue;
        }
        
        // Trim and normalize word
        std::string word = StringUtils::trim(line);
        word = StringUtils::toLower(word);
        
        if (!word.empty()) {
            dictionary_.insert(word);
        }
    }
    
    file.close();
    return true;
}

void WordChecker::loadDefaultDictionary() {
    dictionary_.clear();
    for (const auto& word : DEFAULT_DICTIONARY) {
        dictionary_.insert(word);
    }
}

bool WordChecker::isWord(const std::string& word) const {
    std::string normalized = normalizeWord(word);
    return dictionary_.find(normalized) != dictionary_.end();
}

int WordChecker::countWords(const std::string& text, int min_length) const {
    auto words = extractPotentialWords(text);
    int count = 0;
    
    for (const auto& word : words) {
        if (word.length() >= static_cast<size_t>(min_length) && isWord(word)) {
            count++;
        }
    }
    
    return count;
}

std::vector<std::string> WordChecker::extractWords(const std::string& text, int min_length) const {
    std::vector<std::string> found_words;
    auto potential_words = extractPotentialWords(text);
    
    for (const auto& word : potential_words) {
        if (word.length() >= static_cast<size_t>(min_length) && isWord(word)) {
            found_words.push_back(word);
        }
    }
    
    return found_words;
}

size_t WordChecker::getDictionarySize() const {
    return dictionary_.size();
}

bool WordChecker::containsAnyWord(const std::string& text, int min_length) const {
    auto potential_words = extractPotentialWords(text);
    
    for (const auto& word : potential_words) {
        if (word.length() >= static_cast<size_t>(min_length) && isWord(word)) {
            return true;
        }
    }
    
    return false;
}

std::string WordChecker::normalizeWord(const std::string& word) {
    std::string trimmed = StringUtils::trim(word);
    return StringUtils::toLower(trimmed);
}

std::vector<std::string> WordChecker::extractPotentialWords(const std::string& text) {
    std::vector<std::string> words;
    std::string current_word;
    
    for (char c : text) {
        if (std::isalpha(c)) {
            current_word += std::tolower(c);
        } else {
            if (!current_word.empty()) {
                words.push_back(current_word);
                current_word.clear();
            }
        }
    }
    
    if (!current_word.empty()) {
        words.push_back(current_word);
    }
    
    return words;
}

} // namespace textgen
