#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

// removes spaces at the start and end
void trim_whitespace(char *s)
{
    size_t len = strlen(s);
    size_t start = 0;

    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }

    /* then skip the spaces at the beginning and shift the text left */
    while (s[start] != '\0' && isspace((unsigned char)s[start])) {
        start++;
    }
    if (start > 0) {
        memmove(s, s + start, strlen(s + start) + 1);
    }
}

// converts text to int, rejects things like 12abc
int parse_int(const char *s, int *out)
{
    char *end;
    long value;

    errno = 0;
    value = strtol(s, &end, 10);

    /* end == s      -> no digits at all
     * *end != '\0'  -> extra characters after the number ("12abc")
     * ERANGE / limits -> number too big for an int */
    if (end == s || *end != '\0' || errno == ERANGE ||
        value > INT_MAX || value < INT_MIN) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

// converts text to float and rejects bad input
int parse_float(const char *s, float *out)
{
    char *end;
    double value;

    errno = 0;
    value = strtod(s, &end);

    if (end == s || *end != '\0' || errno == ERANGE || !isfinite(value)) {
        return 0;
    }
    *out = (float)value;
    return 1;
}

// makes the whole string uppercase
void to_upper_str(char *s)
{
    for (; *s != '\0'; s++) {
        *s = (char)toupper((unsigned char)*s);
    }
}

// compares two strings without caring about case
int compare_ignore_case(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        int ca = tolower((unsigned char)*a);
        int cb = tolower((unsigned char)*b);
        if (ca != cb) {
            return ca - cb;
        }
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

// returns 1 if two strings are the same
int equals_ignore_case(const char *a, const char *b)
{
    return compare_ignore_case(a, b) == 0;
}

// checks if part is somewhere inside text
int contains_ignore_case(const char *text, const char *part)
{
    size_t text_len = strlen(text);
    size_t part_len = strlen(part);
    size_t i, k;

    if (part_len == 0) {
        return 1;
    }
    if (part_len > text_len) {
        return 0;
    }

    /* try every possible starting position inside text */
    for (i = 0; i + part_len <= text_len; i++) {
        k = 0;
        while (k < part_len &&
               tolower((unsigned char)text[i + k]) ==
               tolower((unsigned char)part[k])) {
            k++;
        }
        if (k == part_len) {
            return 1;
        }
    }
    return 0;
}

// only letters, - and non English letters are allowed
int is_valid_name(const char *s)
{
    if (s[0] == '\0') {
        return 0;
    }
    for (; *s != '\0'; s++) {
        unsigned char c = (unsigned char)*s;
        /* c >= 128 means a part of a non-ASCII letter (UTF-8), e.g. ə */
        if (!(isalpha(c) || c >= 128 || c == '-')) {
            return 0;
        }
    }
    return 1;
}

// only letters, digits and - are allowed
int is_valid_plate(const char *s)
{
    if (s[0] == '\0') {
        return 0;
    }
    for (; *s != '\0'; s++) {
        unsigned char c = (unsigned char)*s;
        if (!(isalnum(c) || c == '-')) {
            return 0;
        }
    }
    return 1;
}
