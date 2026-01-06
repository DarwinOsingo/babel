# TextGen - Usage Examples and Guide

## Quick Start

### Basic Usage

```bash
# Default: generates infinite strings, 60 chars each
./textgen

# Generate exactly 100 strings and stop
./textgen --count 100

# Generate shorter strings (20 chars)
./textgen --length 20 --count 100
```

### Filter Examples

#### Show only strings with words

```bash
# Only show strings with at least 1 recognizable word
./textgen --min-words 1 --count 50

# Only show strings with 2+ words
./textgen --min-words 2 --count 100

# Only show strings with 3+ words (harder to find!)
./textgen --min-words 3 --length 100 --count 1000
```

#### Find strings containing specific text

```bash
# Find strings containing "the"
./textgen --contains "the" --count 100

# Find strings containing "hello" (case-insensitive)
./textgen --contains "hello" --length 80 --count 500

# Combine filters: must have "the" AND 2+ words
./textgen --contains "the" --min-words 2 --count 100
```

#### Limit gibberish

```bash
# Don't allow more than 4 consecutive consonants
./textgen --max-gibberish 4 --count 100

# Stricter: max 3 consonants in a row
./textgen --max-gibberish 3 --min-words 1 --count 50
```

### Performance Tuning

#### High-speed generation (no delay)

```bash
# Generate 1 million strings as fast as possible
./textgen --delay 0 --threads 4 --count 1000000 --quiet

# Single-threaded at maximum speed
./textgen --delay 0 --count 100000
```

#### Use multiple threads

```bash
# 4 threads for parallel generation
./textgen --threads 4 --count 10000

# 8 threads on high-core systems
./textgen --threads 8 --delay 0 --count 50000

# Run at about 4 threads but query rate/sec
./textgen --threads 4 --stats-interval 5000
```

#### Slower generation (for monitoring/debugging)

```bash
# 500ms delay between each generation
./textgen --delay 500 --min-words 2

# 1 second delay
./textgen --delay 1000 --verbose
```

### File Output

#### Save all interesting strings

```bash
# Save to file (appends by default)
./textgen --min-words 2 --save interesting.txt --count 10000

# Overwrite file instead of appending
./textgen --min-words 2 --save output.txt --save-overwrite --count 5000

# Save with multiple filters
./textgen --min-words 1 --contains "and" --save results.txt --count 1000
```

#### High-volume output

```bash
# Generate 1 million strings and save the ones with 2+ words
./textgen --min-words 2 --save large_output.txt --delay 0 --threads 8 --count 1000000

# Redirect console output to file while saving special strings
./textgen --save special.txt --quiet > generation.log 2>&1
```

### Custom Dictionary

#### Load a custom word list

```bash
# Use embedded dictionary (default)
./textgen --min-words 1 --count 100

# Use custom words
./textgen --dictionary sample_dictionary.txt --min-words 1 --count 100

# Custom words with other options
./textgen --dictionary science_words.txt --min-words 2 --length 120 --count 1000
```

#### Create a custom dictionary

```bash
# Create word list file
cat > domain_words.txt << 'EOF'
database
algorithm
variable
function
testing
development
deployment
EOF

# Use it
./textgen --dictionary domain_words.txt --min-words 2 --count 100
```

### Configuration Files

#### Use config files

```bash
# Load configuration from JSON file
./textgen --config config.json

# Override config file settings with command-line args
./textgen --config config.json --threads 8 --verbose

# View a config file
cat config_production.json
```

#### Example configurations

**config_basic.json:**
```json
{
  "length": 60,
  "delay": 100,
  "threads": 1
}
```

**config_word_hunting.json:**
```json
{
  "length": 100,
  "delay": 0,
  "min_words": 3,
  "max_gibberish": 5,
  "save": "found_words.txt",
  "threads": 4,
  "count": 50000,
  "stats_interval": 1000
}
```

## Real-World Examples

### Example 1: Find Poetic/Natural Strings

Goal: Find strings that look somewhat readable

```bash
./textgen \
  --length 100 \
  --min-words 5 \
  --max-gibberish 6 \
  --save poetry.txt \
  --threads 4 \
  --count 50000 \
  --verbose
```

**Output Format:**
```
[2026-01-06 14:25:30] [#00124] [words:7] maybe this is how the world works with a lot of...
[2026-01-06 14:25:32] [#00456] [words:6] love is the most powerful thing in the world...
```

### Example 2: Linguistic Search

Goal: Find strings containing specific words

```bash
# Search for strings with "hello"
./textgen \
  --length 80 \
  --contains "hello" \
  --save hello_strings.txt \
  --count 100000 \
  --quiet
```

After running, check what you found:
```bash
wc -l hello_strings.txt
head hello_strings.txt
```

### Example 3: High-Performance Batch Processing

Goal: Generate massive dataset quickly

```bash
./textgen \
  --length 50 \
  --delay 0 \
  --threads 8 \
  --min-words 1 \
  --save batch_output.txt \
  --count 1000000 \
  --stats-interval 100000 \
  --quiet
```

Monitor progress in another terminal:
```bash
watch -n 1 'tail batch_output.txt | wc -l'
```

### Example 4: Specific Domain Search

Create domain-specific dictionary:
```bash
cat > programming.txt << 'EOF'
program
code
function
variable
algorithm
software
debug
test
EOF

./textgen \
  --dictionary programming.txt \
  --min-words 2 \
  --length 120 \
  --save programming_hits.txt \
  --count 100000
```

### Example 5: Compare Generation Rates

Test performance across different configurations:

```bash
# Single-threaded baseline
time ./textgen --count 10000 --delay 0 --quiet

# 4-threaded version
time ./textgen --count 10000 --delay 0 --quiet --threads 4

# With filtering (slower due to checking)
time ./textgen --count 10000 --delay 0 --quiet --min-words 1
```

## Debugging and Verbose Mode

### Verbose output shows:

```bash
./textgen --verbose --count 100 --min-words 1
```

Output includes:
- Configuration settings
- Dictionary loading details
- Each filter evaluation
- Thread operations
- File write operations
- Performance metrics

### Quiet mode (minimal output):

```bash
./textgen --quiet --count 10000 --min-words 2 --save results.txt
```

Only shows final statistics, no individual strings.

## Performance Analysis

### Measure generation rate:

```bash
# Generate and time
/usr/bin/time -v ./textgen --count 100000 --delay 0 --threads 4
```

### Profile with verbose output:

```bash
./textgen --verbose --count 5000 --delay 0 --threads 2
```

Monitor CPU and memory:
```bash
# In another terminal
watch -n 0.1 'ps aux | grep textgen'
```

## Data Analysis

### After generating data, analyze it:

```bash
# Count lines
wc -l output.txt

# Find most common strings
sort output.txt | uniq -c | sort -rn | head

# Extract just the strings (remove metadata)
cut -d'] ' -f4- output.txt | head

# Count unique strings
sort output.txt | uniq | wc -l

# Find strings with specific words
grep " the " output.txt | head

# Statistical analysis
cut -d'] ' -f4- output.txt | awk '{print length}' | sort -n | uniq -c
```

## Advanced Patterns

### Chained filtering (AND logic):

```bash
# Must have: 2+ words AND contain "the" AND max 5 consonants
./textgen \
  --min-words 2 \
  --contains "the" \
  --max-gibberish 5 \
  --length 100 \
  --count 10000
```

### Progressive runs:

```bash
# Run 1: Find anything with 1+ words
./textgen --min-words 1 --save run1.txt --count 100000

# Run 2: Find things with 2+ words
./textgen --min-words 2 --save run2.txt --count 100000

# Analyze differences
comm -23 <(sort run2.txt) <(sort run1.txt) | head
```

### Create statistics:

```bash
#!/bin/bash
# Save for later analysis
./textgen --min-words 1 --save analysis.txt --count 50000

# Parse and analyze
echo "=== Generation Analysis ==="
echo "Total strings: $(wc -l < analysis.txt)"
echo "Unique strings: $(sort -u analysis.txt | wc -l)"
echo "Avg length: $(cut -d'] ' -f4- analysis.txt | awk '{sum += length; count++} END {print sum/count}')"
```

## Memory Management

For very large datasets:

```bash
# Stream to disk without loading all in memory
./textgen --quiet --count 10000000 --delay 0 > massive.txt

# Process in chunks
split -l 1000000 massive.txt chunk_

# Cleanup
rm massive.txt
```

## Troubleshooting

### If generation is slow:

```bash
# Check if filtering is the issue
./textgen --count 1000 --delay 0 --quiet  # Baseline
./textgen --count 1000 --delay 0 --min-words 1 --quiet  # With filter
./textgen --count 1000 --delay 0 --threads 4 --min-words 1 --quiet  # With threads
```

### If file writing is bottleneck:

```bash
# Use SSD vs HDD
./textgen --save /tmp/ssd_path.txt --count 100000 --delay 0
./textgen --save /mnt/hdd_path.txt --count 100000 --delay 0
```

### High memory usage:

```bash
# Reduce buffer size or thread count
./textgen --threads 1 --delay 0 --count 1000000
```

## Integration with Other Tools

### Pipeline with grep:

```bash
./textgen --quiet --count 1000000 --delay 0 | grep "the" | head -10
```

### Send to database:

```bash
./textgen --quiet --save - --count 10000 | \
  while read line; do
    sqlite3 texts.db "INSERT INTO strings VALUES ('$line')"
  done
```

### Generate and analyze in real-time:

```bash
./textgen --min-words 2 --quiet --count 10000 | \
  while read text; do
    echo "Found: $text"
  done
```

---

**Happy Text Generating!** 📝✨
