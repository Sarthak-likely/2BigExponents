#!/data/data/com.termux/files/usr/bin/bash

echo "==================================="
echo "2BigExponents v3 - Test Suite"
echo "==================================="

# Test 1: Basic small exponents
echo -e "\n📊 Test 1: Small exponents"
echo "2^1  = $(./2big 1) (expected: 2)"
echo "2^2  = $(./2big 2) (expected: 4)"
echo "2^3  = $(./2big 3) (expected: 8)"
echo "2^4  = $(./2big 4) (expected: 16)"
echo "2^5  = $(./2big 5) (expected: 32)"
echo "2^6  = $(./2big 6) (expected: 64)"
echo "2^7  = $(./2big 7) (expected: 128)"
echo "2^8  = $(./2big 8) (expected: 256)"
echo "2^9  = $(./2big 9) (expected: 512)"
echo "2^10 = $(./2big 10) (expected: 1024)"

# Test 2: Known powers
echo -e "\n📊 Test 2: Known powers"
echo "2^20 = $(./2big 20) (expected: 1048576)"
echo "2^30 = $(./2big 30) (expected: 1073741824)"
echo "2^40 = $(./2big 40) (expected: 1099511627776)"
echo "2^50 = $(./2big 50) (expected: 1125899906842624)"

# Test 3: 2^60 (fits in 64-bit)
echo -e "\n📊 Test 3: 2^60 (64-bit boundary)"
echo "2^60 = $(./2big 60)"
echo "Expected: 1152921504606846976"

# Test 4: Head/tail preview
echo -e "\n📊 Test 4: Head/tail preview"
echo "2^1000:"
./2big 1000 --head 20 --tail 20

# Test 5: File output
echo -e "\n📊 Test 5: File output (2^10000)"
./2big 10000 -o test_10000.txt
echo "File size: $(du -h test_10000.txt | cut -f1)"
echo "First 50 chars: $(head -c 50 test_10000.txt)"
echo "Last 50 chars:  $(tail -c 50 test_10000.txt)"
rm test_10000.txt

# Test 6: Benchmark mode
echo -e "\n📊 Test 6: Benchmark (2^100000)"
./2big 100000 -b

# Test 7: Quiet mode
echo -e "\n📊 Test 7: Quiet mode (2^100)"
echo "Should output only digits:"
./2big 100 -q
echo ""

# Test 8: Help
echo -e "\n📊 Test 8: Help"
./2big -h

echo -e "\n==================================="
echo "✅ Tests complete!"
echo "==================================="
