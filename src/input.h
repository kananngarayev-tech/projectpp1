#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>
#include "ticket.h"

/*
 * input.h - safe keyboard input with error control.
 * Every read_* function keeps asking until the user types a valid value,
 * so the rest of the program never receives bad data
 * (for example letters instead of a number).
 */

#define INPUT_BUF_SIZE 128

/* Reads one line (without '\n'), trimmed. If the input ends (Ctrl+D) the
 * program exits normally - all data is already saved by then. */
void read_line(const char *prompt, char *buf, size_t size);

/* Whole number between min and max (inclusive). */
int   read_int(const char *prompt, int min, int max);

/* Decimal number between min and max (inclusive). */
float read_float(const char *prompt, float min, float max);

/* Name: letters only, no spaces, shorter than size. Stored into buf. */
void read_name(const char *prompt, char *buf, size_t size);

/* Plate: letters, digits and - only. Converted to upper case. */
void read_plate(const char *prompt, char *buf, size_t size);

/* Shows a numbered menu of vehicle types / payment states. */
VehicleType read_vehicle_type(void);
PayStatus   read_pay_status(void);

/* Asks a yes/no question. Returns 1 for yes, 0 for no. */
int read_yes_no(const char *prompt);

#endif
