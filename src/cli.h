#ifndef CLI_H
#define CLI_H

#include "ticket.h"

/*
 * cli.h - command-line arguments (argc / argv).
 * Lets the user run an operation directly from the terminal without
 * opening the menu:
 *
 *   ./parking count
 *   ./parking list
 *   ./parking search <field> <value> [<field> <value> ...]
 *   ./parking sort <field> [asc|desc]
 *   ./parking delete <id>
 *   ./parking help
 */

/* Executes the command given in argv. Returns the program exit code
 * (0 = success, 1 = error). */
int run_command_line(TicketList *list, int argc, char *argv[]);

#endif
