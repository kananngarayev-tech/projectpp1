#ifndef STORAGE_H
#define STORAGE_H

#include "ticket.h"

/*
 * storage.h - File I/O. Tickets are saved in a plain text file,
 * ONE TICKET PER LINE, fields separated by spaces:
 *
 *   id plate first last type floor spot hour minute status fee
 *
 * Example:  3 10-AB-123 Kamran Aliyev 0 2 14 13 45 1 4.50
 * (type and status are stored as numbers = the enum values)
 */

#define DATA_FILE "tickets.txt"

/*
 * Reads all tickets from 'filename' and appends them to the list.
 * A missing file is NOT an error (first run: the list just stays empty).
 * Invalid lines are skipped with a warning.
 * Returns the number of tickets loaded, or -1 if memory ran out.
 */
int storage_load(TicketList *list, const char *filename);

/*
 * Writes the whole list to 'filename'.
 * It writes to a temporary file first and then renames it, so a crash in
 * the middle of saving cannot destroy the old data.
 * Returns 1 on success, 0 on failure.
 */
int storage_save(const TicketList *list, const char *filename);

#endif
