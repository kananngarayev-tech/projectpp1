#ifndef MENU_H
#define MENU_H

#include "ticket.h"

/*
 * menu.h - the interactive command-line menu (used when the program is
 * started without arguments). Every change is saved to the data file
 * immediately, so nothing is lost if the program is closed.
 */

/* Runs the menu loop until the user chooses Exit. Returns 0. */
int run_menu(TicketList *list);

#endif
