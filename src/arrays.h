#ifndef ARRAYS_H
#define ARRAYS_H

#include <stddef.h>

#define ARR_OK   0
#define ARR_ERR -1

int is_palindrome(int value);
int put_elements(const int* ptr_array, int size);
int* slice_from_first_palindrome_x10(const int* src, int n, int* out_size);

#endif