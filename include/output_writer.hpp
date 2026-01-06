#ifndef OUTPUT_WRITER_HPP
#define OUTPUT_WRITER_HPP

#include <string>
#include <fstream>
#include <mutex>
#include <vector>

namespace textgen {

class OutputWriter {
public:
    /// Constructor
    OutputWriter(const std::string& filepath = "", bool append = true, bool verbose = false);

    /// Destructor - ensures file is closed properly
    ~OutputWriter();

    /// Write a line to file (thread-safe)
    bool write(const std::string& line);

    /// Flush buffered output to disk
    void flush();

    /// Close the file
    void close();

    /// Check if file is open
    bool isOpen() const;

    /// Enable/disable verbose output
    void setVerbose(bool verbose);

private:
    std::string filepath_;
    std::ofstream file_;
    mutable std::mutex write_mutex_;
    bool append_mode_;
    bool verbose_;
    std::vector<std::string> buffer_;
    static const size_t BUFFER_SIZE = 100; // Flush after N writes

    /// Check if directory exists, create if needed
    bool ensureDirectory(const std::string& path);

    /// Flush buffer to file (assumes mutex is held)
    void flushBuffer();
};

} // namespace textgen

#endif // OUTPUT_WRITER_HPP
