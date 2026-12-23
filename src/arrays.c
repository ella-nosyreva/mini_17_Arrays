#define _CRT_SECURE_NO_WARNINGS
#include "arrays.h"
#include <stdio.h>
#include <stdlib.h>

int is_palindrome(int value)
{
    if (value < 0) {
        return 0;
    }

    int original = value;
    long long reversed = 0;

    while (value > 0) {
        reversed = reversed * 10 + (value % 10);
        value /= 10;
    }

    return (reversed == (long long)original);
}

int put_elements(const int* ptr_array, int size)
{
    if (ptr_array == NULL || size <= 0) {
        return 0;
    }

    for (int i = 0; i < size; i++) {
        printf("a[%d] = %d\n", i, ptr_array[i]);
    }

    return size;
}

int* slice_from_first_palindrome_x10(const int* src, int n, int* out_size)
{
    if (out_size == NULL) {
        return NULL;
    }
    *out_size = 0;

    if (src == NULL || n <= 0) {
        return NULL;
    }

    int found = 0;
    int count = 0;
    int* result = NULL;

    for (int i = 0; i < n; i++) {
        if (!found) {
            if (is_palindrome(src[i])) {
                found = 1;
            }
            else {
                continue;
            }
        }

        int* temp = realloc(result, (size_t)(count + 1) * sizeof(*result));
        if (temp == NULL) {
            free(result);
            *out_size = 0;
            return NULL;
        }

        result = temp;
        result[count] = src[i] * 10;
        count++;
    }

    if (!found) {
        return NULL;
    }

    *out_size = count;
    return result;
}