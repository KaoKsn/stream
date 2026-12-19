#ifndef HELPER_H
#define HELPER_H

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

enum parse_status {
    PARSE_OK,
    PARSE_INVALID_ARGUMENT,
    PARSE_NO_DIGITS,
    PARSE_NEGATIVE,
    PARSE_OUT_OF_RANGE,
    PARSE_TRAILING_CHARACTERS,
    PARSE_INVALID_BASE
};

enum parse_status convert(const char *str, int base, unsigned long *out);

#endif /* ifndef HELPER_H */
