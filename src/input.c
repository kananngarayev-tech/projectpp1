#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "input.h"
#include "utils.h"

// reads one line and throws away extra characters
void read_line(const char *prompt, char *buf, size_t size)
{
    size_t len;

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(buf, (int)size, stdin) == NULL) {
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }

    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        /* The line was longer than the buffer: throw away the rest of it,
         * otherwise it would be read as the answer to the NEXT question. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {

        }
    }
    trim_whitespace(buf);
}

// asks until we get a whole number in range
int read_int(const char *prompt, int min, int max)
{
    char buf[INPUT_BUF_SIZE];
    int value;

    for (;;) {
        read_line(prompt, buf, sizeof buf);

        if (!parse_int(buf, &value)) {
            printf("  Error: please enter a whole number (digits only).\n");
        } else if (value < min || value > max) {
            printf("  Error: the number must be between %d and %d.\n", min, max);
        } else {
            return value;
        }
    }
}

// asks until we get a number in range
float read_float(const char *prompt, float min, float max)
{
    char buf[INPUT_BUF_SIZE];
    float value;

    for (;;) {
        read_line(prompt, buf, sizeof buf);

        if (!parse_float(buf, &value)) {
            printf("  Error: please enter a number (for example 4.50).\n");
        } else if (value < min || value > max) {
            printf("  Error: the number must be between %.2f and %.2f.\n", min, max);
        } else {
            return value;
        }
    }
}

// asks until the name has only letters or -
void read_name(const char *prompt, char *buf, size_t size)
{
    char temp[INPUT_BUF_SIZE];

    for (;;) {
        read_line(prompt, temp, sizeof temp);

        if (!is_valid_name(temp)) {
            printf("  Error: use letters only (no digits, no spaces).\n");
        } else if (strlen(temp) >= size) {
            printf("  Error: too long (maximum %zu characters).\n", size - 1);
        } else {
            snprintf(buf, size, "%s", temp);
            return;
        }
    }
}

// asks for a valid plate and makes it uppercase
void read_plate(const char *prompt, char *buf, size_t size)
{
    char temp[INPUT_BUF_SIZE];

    for (;;) {
        read_line(prompt, temp, sizeof temp);

        if (!is_valid_plate(temp)) {
            printf("  Error: use letters, digits and '-' only (no spaces).\n");
        } else if (strlen(temp) >= size) {
            printf("  Error: too long (maximum %zu characters).\n", size - 1);
        } else {
            to_upper_str(temp);
            snprintf(buf, size, "%s", temp);
            return;
        }
    }
}

// shows the types and returns the chosen one
VehicleType read_vehicle_type(void)
{
    int i;
    printf("Vehicle type:\n");
    for (i = 0; i < VEHICLE_TYPE_COUNT; i++) {
        printf("  %d. %s\n", i + 1, vehicle_type_name((VehicleType)i));
    }
    return (VehicleType)(read_int("Choose a type: ", 1, VEHICLE_TYPE_COUNT) - 1);
}

// shows paid/unpaid and returns the choice
PayStatus read_pay_status(void)
{
    int i;
    printf("Payment status:\n");
    for (i = 0; i < PAY_STATUS_COUNT; i++) {
        printf("  %d. %s\n", i + 1, pay_status_name((PayStatus)i));
    }
    return (PayStatus)(read_int("Choose a status: ", 1, PAY_STATUS_COUNT) - 1);
}

// asks until the answer is y or n
int read_yes_no(const char *prompt)
{
    char buf[INPUT_BUF_SIZE];

    for (;;) {
        read_line(prompt, buf, sizeof buf);

        if (equals_ignore_case(buf, "y") || equals_ignore_case(buf, "yes")) {
            return 1;
        }
        if (equals_ignore_case(buf, "n") || equals_ignore_case(buf, "no")) {
            return 0;
        }
        printf("  Error: please answer y or n.\n");
    }
}
