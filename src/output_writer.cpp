#include "output_writer.hpp"
#include <iostream>
#include <filesystem>

namespace textgen {

OutputWriter::OutputWriter(const std::string& filepath, bool append, bool verbose)
    : filepath_(filepath), append_mode_(append), verbose_(verbose) {
    
    if (!filepath_.empty()) {
        if (ensureDirectory(filepath_)) {
            std::ios_base::openmode mode = std::ios::out;
            if (append) {
                mode |= std::ios::app;
            }
            
            file_.open(filepath_, mode);
            
            if (verbose_ && file_.is_open()) {
                std::cerr << "OutputWriter: File opened at " << filepath_ << " (mode: " 
                         << (append ? "append" : "overwrite") << ")\n";
            }
        }
    }
}

OutputWriter::~OutputWriter() {
    flush();
    close();
}

bool OutputWriter::write(const std::string& line) {
    if (filepath_.empty() || !file_.is_open()) {
        return false;
    }
    
    std::lock_guard<std::mutex> lock(write_mutex_);
    
    buffer_.push_back(line);
    
    if (buffer_.size() >= BUFFER_SIZE) {
        flushBuffer();
    }
    
    return true;
}

void OutputWriter::flush() {
    if (filepath_.empty() || !file_.is_open()) {
        return;
    }
    
    std::lock_guard<std::mutex> lock(write_mutex_);
    flushBuffer();
    file_.flush();
    
    if (verbose_) {
        std::cerr << "OutputWriter: Buffer flushed\n";
    }
}

void OutputWriter::close() {
    if (file_.is_open()) {
        flush();
        file_.close();
        
        if (verbose_) {
            std::cerr << "OutputWriter: File closed\n";
        }
    }
}

bool OutputWriter::isOpen() const {
    return file_.is_open();
}

void OutputWriter::setVerbose(bool verbose) {
    verbose_ = verbose;
}

bool OutputWriter::ensureDirectory(const std::string& path) {
    size_t last_slash = path.find_last_of("/\\");
    if (last_slash == std::string::npos) {
        return true; // File in current directory
    }
    
    std::string dir = path.substr(0, last_slash);
    
    try {
        std::filesystem::create_directories(dir);
        return true;
    } catch (const std::exception& e) {
        if (verbose_) {
            std::cerr << "OutputWriter: Failed to create directory: " << e.what() << "\n";
        }
        return false;
    }
}

void OutputWriter::flushBuffer() {
    // This function assumes mutex is already held
    for (const auto& line : buffer_) {
        file_ << line << "\n";
    }
    buffer_.clear();
}

} // namespace textgen
