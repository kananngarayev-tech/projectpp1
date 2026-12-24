/*
 * Mall Parking System
 * CSCI 1101 - Programming Principles I - Term Project
 *
 * Program flow:
 *   1. load the tickets from the data file into a dynamic array,
 *   2. if command-line arguments were given -> run that one command,
 *      otherwise -> open the interactive menu,
 *   3. free the memory.
 */

#include <stdio.h>

#include "cli.h"
#include "menu.h"
#include "storage.h"
#include "ticket.h"

// loads tickets, runs a command or the menu, then frees memory
int main(int argc, char *argv[])
{
    TicketList list;
    int exit_code;

    list_init(&list);

    if (storage_load(&list, DATA_FILE) < 0) {
        fprintf(stderr, "Error: not enough memory to load %s.\n", DATA_FILE);
        list_free(&list);
        return 1;
    }

    if (argc > 1) {
        exit_code = run_command_line(&list, argc, argv);
    } else {
        exit_code = run_menu(&list);
    }

    list_free(&list);
    return exit_code;
}
