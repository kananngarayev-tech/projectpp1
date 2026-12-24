#ifndef UTILS_H
#define UTILS_H

/*
 * utils.h - small general-purpose helpers for strings and numbers.
 * These functions know nothing about parking tickets, so they could be
 * reused in any other C project.
 */

/* Removes spaces/tabs/newlines from both ends of the string (in place). */
void trim_whitespace(char *s);

/*
 * Converts the WHOLE string to an int / float.
 * Return 1 on success (result stored in *out), 0 if the text is not a
 * valid number (for example "12abc", "", "abc").
 */
int parse_int(const char *s, int *out);
int parse_float(const char *s, float *out);

/* Converts all letters of the string to upper case (in place). */
void to_upper_str(char *s);

/* Case-insensitive string comparison (same result style as strcmp). */
int compare_ignore_case(const char *a, const char *b);

/* Returns 1 if both strings are equal ignoring case, otherwise 0. */
int equals_ignore_case(const char *a, const char *b);

/* Returns 1 if part appears somewhere inside text (ignoring case). */
int contains_ignore_case(const char *text, const char *part);

/*
 * Validation helpers.
 * A valid name: only letters (including non-ASCII letters such as 'ə')
 * and '-', no spaces, not empty.
 * A valid plate: only letters, digits and '-', not empty.
 */
int is_valid_name(const char *s);
int is_valid_plate(const char *s);

#endif
