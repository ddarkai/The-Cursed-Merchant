#!/usr/bin/env bash

set -eu

# Compile the merchant program
gcc -std=c17 -Wall -Wextra -Werror merchant.c -o merchant

# Run the internal C unit tests
./merchant --test

# Check the program's output and exit status
check() {

    local expected_status="$1"
    local expected_text="$2"

    shift 2

    local output
    local status=0

    output=$(./merchant "$@" 2>&1) || status=$?

    if [[ $status != "$expected_status" ||
          $output != *"$expected_text"* ]]; then

        echo "FAIL: ./merchant $*"
        echo "Expected exit $expected_status and '$expected_text'"
        echo "Got exit $status and output:"
        echo "$output"

        exit 1
    fi

    echo "PASS: ./merchant $*"
}

# Test 1: Expected gold with a charm
check 0 "Draw with charm: 50.90" 7 3 50 20 40 5

# Test 2: Recommend purchasing protection
check 0 "Advice: Use your magical charm!" 7 3 50 20 40 5

# Test 3: Expensive charm makes walking away preferable
check 0 "Advice: Walk away!" 7 3 50 20 40 10

# Test 4: Guaranteed winning card
check 0 "Advice: Draw normally!" 100 0 50 10 80 15

# Test 5: Player cannot afford the charm
check 0 "Charm unavailable." 7 3 10 20 40 50

# Test 6: Empty deck
check 1 "The deck needs at least one card." 0 0 50 20 40 5

# Test 7: Invalid protection percentage
check 1 "Invalid Protection" 7 3 50 20 101 5

# Test 8: Negative number of cards
check 1 "Invalid Gold cards" -1 3 50 20 40 5

# Test 9: Non-numeric reward
check 1 "Invalid Reward" 7 3 50 abc 40 5

# Test 10: Missing arguments
check 1 "Usage:" 7 3

echo "All 10 Bash checks passed."