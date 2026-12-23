#!/bin/sh
set -e
gcc -Wall -Wextra -std=c11 src/arrays.c tests/test_arrays.c -o test_arrays
./test_arrays
rm -f test_arrays