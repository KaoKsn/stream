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
