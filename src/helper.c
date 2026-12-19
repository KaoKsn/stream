#include "../include/helper.h"

enum parse_status convert(const char *str, int base, unsigned long *out) {
    char *endptr;

    if (str == NULL || out == NULL)
        return PARSE_INVALID_ARGUMENT;

    if (base != 0 && (base < 2 || base > 36)) {
        return PARSE_INVALID_BASE;
    }

    // Reject negative numbers.
    const unsigned char *p = (const unsigned char *)str;

    while (isspace(*p))
        p++;

    if (*p == '-')
        return PARSE_NEGATIVE;

    // clear errno.
    errno = 0;
    unsigned long value = strtoul(str, &endptr, base);

    if (errno == ERANGE) {
        return PARSE_OUT_OF_RANGE;
    }

    if (endptr == str) {
        return PARSE_NO_DIGITS;
    }

    while (isspace((unsigned char)*endptr))
        endptr++;

    if ((unsigned char)*endptr != '\0')
        return PARSE_TRAILING_CHARACTERS;

    *out = value;
    return PARSE_OK;
}
