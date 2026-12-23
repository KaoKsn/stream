/*
 * stream - A simple HTTP/TCP server written in C.
 * Copyright (C) 2026 KaoKsn
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "../include/helper.h"

#include <assert.h>
#include <limits.h>
#include <stdio.h>

void test_valid_input(void) {
    unsigned long value;
    int n = 4;
    char *values[] = {" 8080", " 65335  ", "1 ", "443", "+80"};

    unsigned long expected[] = {8080, 65335, 1, 443};

    for (int i = 0; i < n; i++) {
        assert(convert(values[i], 10, &value) == PARSE_OK);

        assert(expected[i] == value);
    }
}

void test_no_digit(void) {
    unsigned long value;
    int n = 4;
    char *values[] = {"", "  ", "world", "lol443"};

    for (int i = 0; i < n; i++) {
        assert(convert(values[i], 10, &value) == PARSE_NO_DIGITS);
    }
}

void test_negative(void) {
    unsigned long value;
    assert(convert("-443", 10, &value) == PARSE_NEGATIVE);
}

void test_out_of_range(void) {
    unsigned long value;
    char str[128] = {0};

    snprintf(str, 127, "%lu0", ULONG_MAX);
    assert(convert(str, 10, &value) == PARSE_OUT_OF_RANGE);
}

void test_invalid_base(void) {
    unsigned long value;
    int n = 3;
    int base[] = {-2, 1, 37};

    for (int i = 0; i < n; i++) {
        assert(convert("8", base[i], &value) == PARSE_INVALID_BASE);
    }
}

void test_valid_base(void) {
    unsigned long value;
    int n = 4;
    int base[] = {2, 36, 0, 10};

    const unsigned long expected[] = {2, 36, 10, 10};

    for (int i = 0; i < n; i++) {
        assert(convert("10", base[i], &value) == PARSE_OK);
        assert(value == expected[i]);
    }
}

void test_automatic_base_detection(void) {
    unsigned long value;
    assert(convert("010", 0, &value) == PARSE_OK);
    assert(value == 8);

    assert(convert("0x10", 0, &value) == PARSE_OK);
    assert(value == 16);
}

void test_trailing_characters(void) {
    unsigned long value;
    int n = 3;

    char *values[] = {"808a8", " 65335 a ", "1a "};

    for (int i = 0; i < n; i++) {
        assert(convert(values[i], 10, &value) == PARSE_TRAILING_CHARACTERS);
    }
}

void test_invalid_arguments(void) {
    unsigned long value;
    assert(convert(NULL, 10, &value) == PARSE_INVALID_ARGUMENT);
    assert(convert("80", 10, NULL) == PARSE_INVALID_ARGUMENT);
}

void test_output_unchanged_on_failure(void) {
    unsigned long value = 8;
    assert(convert("8in", 10, &value) == PARSE_TRAILING_CHARACTERS);
    assert(value == 8);
}

int main(void) {
    test_valid_input();
    test_negative();
    test_out_of_range();
    test_no_digit();
    test_trailing_characters();
    test_invalid_base();
    test_valid_base();
    test_output_unchanged_on_failure();
    test_invalid_arguments();

    printf("[PASS]\n");
    return 0;
}
