#include "generator.hpp"
#include <algorithm>
#include <random>

namespace textgen {

// Default character set: a-z, space, and basic punctuation
const std::string TextGenerator::DEFAULT_CHARSET = "abcdefghijklmnopqrstuvwxyz .!?,;:\"-";

// Thread-local random engine and distribution
thread_local std::mt19937 TextGenerator::engine_;
thread_local std::uniform_int_distribution<> TextGenerator::distribution_;

TextGenerator::TextGenerator(int length, const std::string& charset)
    : length_(length) {
    
    if (charset.empty()) {
        charset_ = DEFAULT_CHARSET;
    } else {
        charset_ = charset;
    }
    
    // Seed the engine with a random device
    std::random_device rd;
    engine_.seed(rd());
    distribution_ = std::uniform_int_distribution<>(0, charset_.length() - 1);
}

std::string TextGenerator::generate() {
    std::string result;
    result.reserve(length_);
    
    for (int i = 0; i < length_; ++i) {
        result += charset_[distribution_(engine_)];
    }
    
    return result;
}

void TextGenerator::setLength(int length) {
    if (length > 0) {
        length_ = length;
    }
}

int TextGenerator::getLength() const {
    return length_;
}

void TextGenerator::setCharset(const std::string& charset) {
    if (!charset.empty()) {
        charset_ = charset;
        // Update distribution range
        distribution_ = std::uniform_int_distribution<>(0, charset_.length() - 1);
    }
}

const std::string& TextGenerator::getCharset() const {
    return charset_;
}

void TextGenerator::reseed() {
    std::random_device rd;
    engine_.seed(rd());
}

} // namespace textgen
