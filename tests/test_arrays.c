#include "../src/arrays.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void test_is_palindrome(void)
{
    assert(is_palindrome(0) == 1);
    assert(is_palindrome(7) == 1);
    assert(is_palindrome(121) == 1);
    assert(is_palindrome(1221) == 1);
    assert(is_palindrome(123) == 0);
    assert(is_palindrome(-121) == 0);
    assert(is_palindrome(10) == 0);
}

static void test_slice_basic(void)
{
    int src[] = { 12, 34, 121, 5, 10 };
    int out_size = -1;
    int* res = slice_from_first_palindrome_x10(src, 5, &out_size);

    assert(res != NULL);
    assert(out_size == 3);
    assert(res[0] == 1210);
    assert(res[1] == 50);
    assert(res[2] == 100);

    free(res);
}

static void test_slice_no_palindromes(void)
{
    int src[] = { -5, 12, 34, 56 };
    int out_size = 99;
    int* res = slice_from_first_palindrome_x10(src, 4, &out_size);

    assert(res == NULL);
    assert(out_size == 0);
}

static void test_slice_first_element(void)
{
    int src[] = { 0, 12, 13 };
    int out_size = 0;
    int* res = slice_from_first_palindrome_x10(src, 3, &out_size);

    assert(res != NULL);
    assert(out_size == 3);
    assert(res[0] == 0);
    assert(res[1] == 120);
    assert(res[2] == 130);

    free(res);
}

static void test_slice_invalid_args(void)
{
    int out_size = 5;
    int* res = slice_from_first_palindrome_x10(NULL, 5, &out_size);
    assert(res == NULL);
    assert(out_size == 0);

    int src[] = { 121 };
    out_size = 5;
    res = slice_from_first_palindrome_x10(src, 0, &out_size);
    assert(res == NULL);
    assert(out_size == 0);
}

int main(void)
{
    test_is_palindrome();
    test_slice_basic();
    test_slice_no_palindromes();
    test_slice_first_element();
    test_slice_invalid_args();

    printf("All 5 unit test suites passed.\n");
    return 0;
}