#ifndef TEXT_GENERATOR_HPP
#define TEXT_GENERATOR_HPP

#include <string>
#include <random>

namespace textgen {

class TextGenerator {
public:
    /// Constructor
    TextGenerator(int length = 60, const std::string& charset = "");

    /// Generate a random string of configured length
    std::string generate();

    /// Set string length
    void setLength(int length);

    /// Get current string length
    int getLength() const;

    /// Set custom character set
    void setCharset(const std::string& charset);

    /// Get character set
    const std::string& getCharset() const;

    /// Reset the generator with new seed
    void reseed();

private:
    int length_;
    std::string charset_;
    
    /// Default character set: a-z, space, and basic punctuation
    static const std::string DEFAULT_CHARSET;

    /// Initialize random device and engine (thread-local)
    thread_local static std::mt19937 engine_;
    thread_local static std::uniform_int_distribution<> distribution_;
};

} // namespace textgen

#endif // TEXT_GENERATOR_HPP
