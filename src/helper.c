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
