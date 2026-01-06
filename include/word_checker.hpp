#ifndef WORD_CHECKER_HPP
#define WORD_CHECKER_HPP

#include <string>
#include <unordered_set>
#include <vector>

namespace textgen {

class WordChecker {
public:
    /// Constructor - loads embedded dictionary by default
    WordChecker(bool use_embedded = true);

    /// Load dictionary from file (one word per line)
    bool loadDictionary(const std::string& filepath);

    /// Load embedded default dictionary
    void loadDefaultDictionary();

    /// Check if a word exists in dictionary (case-insensitive)
    bool isWord(const std::string& word) const;

    /// Count recognizable words in a string
    int countWords(const std::string& text, int min_length = 3) const;

    /// Get list of recognized words in text
    std::vector<std::string> extractWords(const std::string& text, int min_length = 3) const;

    /// Get size of dictionary
    size_t getDictionarySize() const;

    /// Check if string contains any word from dictionary
    bool containsAnyWord(const std::string& text, int min_length = 3) const;

private:
    std::unordered_set<std::string> dictionary_;
    
    /// Helper to normalize word (lowercase, trim)
    static std::string normalizeWord(const std::string& word);

    /// Extract potential words (space-separated tokens) from text
    static std::vector<std::string> extractPotentialWords(const std::string& text);
};

} // namespace textgen

#endif // WORD_CHECKER_HPP
