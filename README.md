# TextGen - Random Text Generator (Library of Babel Lite)

A C++ command-line application that generates random text strings to explore the concept that all possible text combinations exist within the space of randomized character arrangements.

## Features

- **Efficient Random Generation**: Uses `std::mt19937` for high-quality randomness
- **Configurable String Length**: Generate strings from 1 to 10,000 characters
- **Advanced Filtering**:
  - `--min-words N`: Only display strings containing at least N recognizable English words
  - `--contains "text"`: Find strings containing specific substrings (case-insensitive)
  - `--max-gibberish N`: Limit consecutive consonants without vowels
- **Built-in Dictionary**: Embedded list of 1,000+ common English words for fast, portable word detection
- **File I/O**: Save interesting strings to file with timestamps and metadata
- **Multi-threaded Generation**: Support for up to 16 concurrent generation threads
- **Statistics Tracking**: Real-time display of generation rate, interesting string count, and runtime
- **Configuration Files**: Load settings from JSON configuration files
- **Graceful Shutdown**: Clean exit with Ctrl+C and final statistics display

## Building

### Prerequisites
- C++17 compatible compiler (g++, clang++)
- CMake 3.10+
- Standard C++ library with threading support

### Build Steps

```bash
# Create build directory
mkdir -p build
cd build

# Generate build files
cmake ..

# Build the application
make

# (Optional) Install to /usr/local/bin
sudo make install
```

### Alternative Build (without CMake)

```bash
g++ -std=c++17 -O3 -Wall -Wextra -pthread \
    src/main.cpp src/utils.cpp src/generator.cpp \
    src/word_checker.cpp src/statistics.cpp \
    src/config.cpp src/output_writer.cpp \
    -o textgen
```

## Usage

### Basic Examples

```bash
# Generate random 50-character strings
./textgen

# Generate longer strings with 2+ words
./textgen --length 100 --min-words 2

# Generate and save interesting strings
./textgen --min-words 3 --save output.txt

# Multi-threaded generation (4 threads)
./textgen --threads 4 --count 10000 --save results.txt

# Find strings containing specific text
./textgen --contains "hello" --length 80

# Load custom configuration
./textgen --config myconfig.json
```

### Command-Line Options

```
Options:
  --length N            String length (default: 60, min: 1, max: 10000)
  --delay MS            Delay between generations in ms (default: 100, min: 0)
  --min-words N         Only show strings with N+ words (default: 0)
  --contains "text"     Only show strings containing substring
  --max-gibberish N     Max consecutive consonants (default: unlimited)
  --save FILE           Save interesting strings to file (append mode)
  --save-overwrite      Overwrite save file instead of appending
  --dictionary FILE     Load custom word list (one word per line)
  --count N             Generate N strings then exit (default: infinite)
  --stats-interval N    Show statistics every N strings (default: 1000)
  --threads N           Number of generation threads (default: 1, max: 16)
  --config FILE         Load configuration from JSON file
  --verbose             Show detailed debug information
  --quiet, -q           Suppress normal output, only show matching strings
  --help, -h            Show this help message
  --version, -v         Show version information
```

## Configuration Files

Create a `config.json` file to load default settings:

```json
{
  "length": 80,
  "delay": 50,
  "min_words": 2,
  "save": "interesting.txt",
  "dictionary": "custom_words.txt",
  "threads": 4,
  "stats_interval": 500,
  "verbose": false,
  "quiet": false
}
```

Command-line arguments override configuration file settings.

## Character Set

The default character set includes:
- Lowercase letters: `a-z`
- Space character
- Basic punctuation: `.!?,;:"-`

This can be modified in the source code by editing the `DEFAULT_CHARSET` constant in `generator.hpp`.

## Custom Dictionary

Provide a custom word list as plain text (one word per line):

```
hello
world
programming
cat
```

Load it with: `./textgen --dictionary mywords.txt`

## Output Format

### Console Output
```
[#00001] jkwvm qpxnz the cat mwwpx lives in a house near the tree
          └─ Words: 7 (the, cat, lives, in, a, house, near)

[#01000] ═══════════════════════════════════════
          Statistics:
          Generated: 1,000 strings
          Rate: 245,382/sec
          Interesting: 12 (1.2%)
          Runtime: 4.2s
          ═══════════════════════════════════════
```

### Save File Format (TSV)
```
[2026-01-06 14:23:45] [#00001] [words:7] jkwvm qpxnz the cat mwwpx lives in a house
[2026-01-06 14:23:46] [#00005] [words:3] hello world programming in string form
```

## Performance

- **Generation Rate**: ~250,000 strings/sec on modern hardware (single thread)
- **Memory**: Minimal footprint with word dictionary (~100KB for embedded list)
- **Scalability**: Linear improvement with additional threads (up to 16)

### Optimization Tips

1. Use multiple threads: `--threads 4` or more
2. Reduce delay for faster generation: `--delay 0`
3. Compile with optimizations: `-O3` flag
4. Use shorter strings for higher rates: `--length 30`

## Filtering Behavior

Filters use **AND** logic (all must match):

```bash
# Only strings with 2+ words AND containing "the"
./textgen --min-words 2 --contains "the"

# Strings with 2+ words AND max 6 consonants AND containing "hello"
./textgen --min-words 2 --max-gibberish 6 --contains "hello"
```

## Signal Handling

- **Ctrl+C** (SIGINT): Gracefully shut down, display final statistics, flush all output
- Ensures no data loss in save file
- Properly joins all worker threads before exit

## Future Enhancements

- [ ] UTF-8 support for international characters
- [ ] Regex pattern matching for filters
- [ ] Markov chain generation mode
- [ ] JSON/CSV export formats
- [ ] Web API mode (HTTP server)
- [ ] Real-time statistics dashboard
- [ ] Distributed generation across network

## Development

### Running Tests

```bash
# Build and run tests
cd build
cmake .. -DENABLE_TESTS=ON
make
./textgen_test
```

### Code Structure

```
textgen/
├── include/
│   ├── utils.hpp              # String utilities, validators, formatting
│   ├── generator.hpp          # Random string generation
│   ├── word_checker.hpp       # Dictionary and word detection
│   ├── statistics.hpp         # Thread-safe counters
│   ├── config.hpp             # CLI parsing and config files
│   ├── output_writer.hpp      # Thread-safe file writing
│   └── default_words.hpp      # Embedded word dictionary
├── src/
│   ├── main.cpp               # Entry point, main loop
│   ├── utils.cpp              # Implementation
│   ├── generator.cpp          # Implementation
│   ├── word_checker.cpp       # Implementation
│   ├── statistics.cpp         # Implementation
│   ├── config.cpp             # Implementation
│   └── output_writer.cpp      # Implementation
├── tests/
│   └── test_all.cpp           # Comprehensive unit tests
├── CMakeLists.txt             # Build configuration
└── README.md                  # This file
```

### Thread Safety

- **Random Generation**: Each thread has its own MT19937 engine (thread_local)
- **Statistics**: Atomic counters for lock-free increments
- **File Writing**: Mutex-protected file operations with buffering
- **Console Output**: Coordinated to prevent output garbling

## Performance Profiling

Enable verbose mode for detailed timing information:

```bash
./textgen --verbose --count 1000 --threads 4
```

Output includes:
- Random seed used
- Dictionary loading time
- Filter evaluation results
- Thread creation/destruction timing
- File write operations

## License

MIT License - See LICENSE file for details

## Examples

### Example 1: Find Poetic Strings

```bash
./textgen --length 100 --min-words 5 --contains "love" --save poetry.txt
```

### Example 2: High-Performance Generation

```bash
./textgen --threads 8 --delay 0 --length 50 --count 100000 --save fast.txt
```

### Example 3: Custom Dictionary

```bash
# Create word list
echo -e "programming\ncomputer\nscience" > cs_words.txt

# Generate with custom words
./textgen --dictionary cs_words.txt --min-words 2
```

### Example 4: Batch Processing

```bash
# Configuration for batch processing
cat > batch.json << 'EOF'
{
  "length": 150,
  "threads": 8,
  "min_words": 3,
  "count": 50000,
  "save": "batch_output.txt",
  "stats_interval": 5000
}
EOF

./textgen --config batch.json --verbose
```

## Troubleshooting

### High CPU Usage
- Reduce thread count: `--threads 2`
- Add delay: `--delay 10`
- Use shorter strings: `--length 30`

### Slow File Writing
- Increase buffer size (modify source code)
- Use SSD instead of HDD
- Reduce `--threads` for sequential writes

### Dictionary File Not Found
- Verify file path: `ls -la mywords.txt`
- Check permissions: `chmod 644 mywords.txt`
- Use absolute path: `--dictionary /full/path/to/words.txt`

### Out of Memory
- Reduce thread count
- Reduce string length
- Disable save file (stream to `/dev/null` for testing)

## Contributing

Contributions welcome! Areas for improvement:
- Additional filter types
- Performance optimizations
- Better error messages
- Extended documentation

## Contact

For bugs, suggestions, or feedback, please open an issue on GitHub.

---

**Inspired by:** Jorge Luis Borges' "The Library of Babel" - a thought experiment about infinite randomness and the nature of all possible texts.
