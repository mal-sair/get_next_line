#!/bin/bash

# Colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
RESET='\033[0m'

echo -e "${BLUE}=== Get Next Line Leak Testing Script ===${RESET}"

# Function to compile and test
test_with_valgrind() {
    local test_file=$1
    local output_exe=$2
    local sources=$3
    local description=$4

    echo -e "${YELLOW}Compiling $description...${RESET}"
    if gcc -Wall -Wextra -Werror -o "$output_exe" "$test_file" $sources; then
        echo -e "${GREEN}Compilation successful${RESET}"
        echo -e "${YELLOW}Running with valgrind...${RESET}"
        local valgrind_output
        valgrind_output=$(valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes "./$output_exe" 2>&1)
        echo "$valgrind_output"
        
        # Extract and highlight heap summary
        local heap_summary
        heap_summary=$(echo "$valgrind_output" | grep "total heap usage")
        if [ -n "$heap_summary" ]; then
            echo -e "${BLUE}=== HEAP SUMMARY ===${RESET}"
            echo -e "\033[1;32;42m$heap_summary${RESET}"
        fi
        
        echo -e "${BLUE}Valgrind test completed for $description${RESET}"
        echo ""
    else
        echo -e "${RED}Compilation failed for $description${RESET}"
        echo ""
    fi
}

# Test normal version
if [ -f "leak_test_normal.c" ]; then
    test_with_valgrind "leak_test_normal.c" "leak_test_normal" "get_next_line.c get_next_line_utils.c" "Normal Get Next Line"
else
    echo -e "${RED}leak_test_normal.c not found${RESET}"
fi

# Test bonus version
if [ -f "leak_test_bonus.c" ]; then
    test_with_valgrind "leak_test_bonus.c" "leak_test_bonus" "get_next_line_bonus.c get_next_line_utils_bonus.c" "Bonus Get Next Line"
else
    echo -e "${RED}leak_test_bonus.c not found${RESET}"
fi

# Test comprehensive test (normal version)
if [ -f "comprehensive_test.c" ]; then
    test_with_valgrind "comprehensive_test.c" "comprehensive_test" "get_next_line.c get_next_line_utils.c" "Comprehensive Test"
else
    echo -e "${RED}comprehensive_test.c not found${RESET}"
fi

# Test existing test files
if [ -f "test_bonus.c" ]; then
    test_with_valgrind "test_bonus.c" "test_bonus_exe" "get_next_line_bonus.c get_next_line_utils_bonus.c" "Existing Bonus Test"
fi

if [ -f "test_memory_simple.c" ]; then
    test_with_valgrind "test_memory_simple.c" "test_memory_simple_exe" "get_next_line.c get_next_line_utils.c" "Memory Simple Test"
fi

echo -e "${BLUE}=== Leak Testing Complete ===${RESET}"
echo -e "${YELLOW}Check the valgrind output above for any memory leaks${RESET}"
