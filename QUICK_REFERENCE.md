# TextGen - Quick Reference Guide

## Installation

```bash
cd /home/darwin/postmo/babel
g++ -std=c++17 -O3 -pthread -o textgen src/*.cpp -I./include
```

## Quick Commands

### Show Help
```bash
./textgen --help
./textgen -h
```

### Show Version
```bash
./textgen --version
./textgen -v
```

### Basic Generation
```bash
# Default: 60-char strings, 100ms delay
./textgen

# Generate 100 strings
./textgen --count 100

# Generate 50-character strings
./textgen --length 50
```

### Filtering

```bash
# Show strings with 2+ recognizable words
./textgen --min-words 2

# Show strings containing "hello"
./textgen --contains "hello"

# Limit gibberish (max 5 consonants in a row)
./textgen --max-gibberish 5

# Combine filters (all must match - AND logic)
./textgen --min-words 2 --contains "the" --max-gibberish 6
```

### Performance

```bash
# Fast generation (no delay)
./textgen --delay 0

# Use multiple threads
./textgen --threads 4

# Generate a million strings
./textgen --count 1000000 --delay 0 --threads 8
```

### File Output

```bash
# Save interesting strings
./textgen --min-words 1 --save output.txt

# Overwrite file instead of append
./textgen --save output.txt --save-overwrite

# Save with metadata
./textgen --save results.txt --min-words 2 --count 10000
```

### Quiet Mode

```bash
# Suppress output, only show final stats
./textgen --quiet --count 1000

# Equivalent short form
./textgen -q --count 1000
```

### Verbose Mode

```bash
# Show detailed configuration and operations
./textgen --verbose --count 100
```

### Dictionary

```bash
# Use built-in dictionary (default)
./textgen --min-words 1

# Load custom word list
./textgen --dictionary mywords.txt --min-words 2
```

### Configuration

```bash
# Load from JSON config file
./textgen --config config.json

# Override config settings with CLI args
./textgen --config config.json --threads 8 --verbose
```

## Configuration File (JSON)

```json
{
  "length": 80,
  "delay": 50,
  "min_words": 2,
  "save": "output.txt",
  "threads": 4,
  "count": 10000,
  "stats_interval": 500,
  "verbose": false,
  "quiet": false
}
```

## Output Examples

### Console Output
```
TextGen v1.0 - Initialized
Dictionary: 1,054 words loaded
Filters: min-words=2
Threads: 1 | Length: 60 chars
Press Ctrl+C to stop gracefully
------------------------------------------------------------

[#00001] hello world and some more text here with words...
[#00002] the book is on the table in the library room...
```

### Save File Format (TSV)
```
[2026-01-06 14:23:45] [#00001] [words:7] hello world and some more text
[2026-01-06 14:23:46] [#00005] [words:4] the cat and dog play together
```

## Performance Tips

| Scenario | Command |
|----------|---------|
| Maximum speed | `--threads 8 --delay 0` |
| Balanced | `--threads 4 --delay 50` |
| Single-threaded | `--threads 1 --delay 0` |
| Verbose debugging | `--verbose --count 100` |
| Quiet batch mode | `--quiet --count 1000000` |

## Common Workflows

### Find Readable Strings
```bash
./textgen --min-words 3 --max-gibberish 6 --length 100 --save results.txt
```

### Fast Batch Processing
```bash
./textgen --delay 0 --threads 8 --count 1000000 --save batch.txt --quiet
```

### Search for Specific Text
```bash
./textgen --contains "love" --min-words 2 --save love_strings.txt
```

### Domain-Specific Search
```bash
./textgen --dictionary programming.txt --min-words 2 --count 100000
```

## Keyboard Shortcuts

| Key | Action |
|-----|--------|
| Ctrl+C | Gracefully stop and show final stats |

## Error Messages

| Error | Solution |
|-------|----------|
| `String length must be between 1 and 10000` | Use `--length` value in range |
| `Thread count must be between 1 and 16` | Use `--threads` between 1-16 |
| `Cannot open save file` | Check write permissions, create parent dirs |
| `Dictionary file not found` | Verify `--dictionary` file path exists |
| `Invalid config file` | Check JSON syntax in config file |

## Testing

```bash
# Run unit tests
g++ -std=c++17 -O2 -pthread tests/test_all.cpp src/*.cpp -I./include -o test_runner
./test_runner
```

## Building Variants

```bash
# Release (optimized)
g++ -std=c++17 -O3 -pthread -o textgen src/*.cpp -I./include

# Debug (with symbols)
g++ -std=c++17 -g -pthread -o textgen_debug src/*.cpp -I./include

# Static (no dependencies)
g++ -std=c++17 -O3 -static -pthread -o textgen src/*.cpp -I./include
```

## File Locations

```
/home/darwin/postmo/babel/
├── textgen                    # Compiled executable
├── src/                       # Source code
├── include/                   # Headers
├── tests/                     # Unit tests
├── README.md                  # Full documentation
├── BUILD.md                   # Build guide
├── EXAMPLES.md               # Usage examples
├── PROJECT_OVERVIEW.md       # Architecture
└── config_*.json            # Sample configs
```

## Environment Variables

None required. The application is self-contained.

## Troubleshooting

### Slow Generation?
- Try: `--delay 0 --threads 4`
- Check filter complexity

### High Memory Usage?
- Reduce `--threads`
- Reduce `--length`

### File Not Created?
- Check directory permissions
- Verify save file is filtered for strings

## Statistics Display

The statistics show:
- **Generated**: Total strings created
- **Rate**: Strings per second (rolling average)
- **Interesting**: Count of filtered matches
- **Runtime**: Total elapsed time

## One-Liners

```bash
# Generate 1M strings with 2+ words, save to file
./textgen --count 1000000 --delay 0 --threads 8 --min-words 2 --save big.txt --quiet

# Find "hello" in 100k tries
./textgen --count 100000 --contains "hello" --save found.txt --quiet

# Profile generation speed
time ./textgen --count 100000 --delay 0 --quiet

# Test with custom words
./textgen --dictionary sample_dictionary.txt --min-words 2 --count 1000

# Stream to pipe
./textgen --quiet --count 1000 | head -10
```

## Resources

- **README.md**: Features and installation
- **BUILD.md**: Detailed build instructions
- **EXAMPLES.md**: Real-world use cases
- **PROJECT_OVERVIEW.md**: Architecture details

---

**Version**: 1.0  
**Language**: C++17  
**License**: MIT

For more information, see the full documentation files.
