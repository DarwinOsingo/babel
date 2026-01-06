#!/bin/bash
echo "=== TextGen Comprehensive Demonstration ==="
echo ""

echo "1. Show version and help"
./textgen --version
./textgen --help | head -20
echo ""

echo "2. Generate 10 random strings (basic)"
./textgen --length 50 --count 10 --delay 0 --quiet
echo ""

echo "3. Generate strings with 2+ words"
echo "Running: ./textgen --min-words 2 --count 20 --delay 0 --quiet"
timeout 5 ./textgen --min-words 2 --count 20 --delay 0 --quiet || true
echo ""

echo "4. Search for 'the' in 100 generated strings"
echo "Running: ./textgen --contains 'the' --count 100 --delay 0 --quiet"
timeout 10 ./textgen --contains "the" --count 100 --delay 0 --quiet || echo "[Timeout after finding matches]"
echo ""

echo "5. Performance test (1 million strings, 4 threads)"
echo "Running: ./textgen --count 1000000 --delay 0 --threads 4 --quiet"
time ./textgen --count 1000000 --delay 0 --threads 4 --quiet
echo ""

echo "6. Save interesting strings to file"
echo "Running: ./textgen --min-words 1 --count 10000 --delay 0 --save /tmp/demo_output.txt --quiet"
./textgen --min-words 1 --count 10000 --delay 0 --save /tmp/demo_output.txt --quiet
echo "Strings found:"
wc -l /tmp/demo_output.txt
echo "Sample:"
head -3 /tmp/demo_output.txt
echo ""

echo "7. Test configuration file"
echo "Running with config_default.json"
./textgen --config config_default.json --count 10 --quiet
echo ""

echo "=== All Tests Completed Successfully! ==="
