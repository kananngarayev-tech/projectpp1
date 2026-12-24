#ifndef SEARCH_H
#define SEARCH_H

#include "ticket.h"

/*
 * search.h - searching, filtering and sorting.
 *
 * A Filter describes what the user is looking for. For every searchable
 * field there is a "use_" flag: if it is 0 the field is ignored, if it is 1
 * the ticket must match it. A ticket is returned only if it matches ALL
 * active criteria, so ANY combination of the 11 fields can be searched.
 *
 * The 11 searchable fields (8 attributes + sub-attributes of the nested
 * structs): id, plate, first, last, type, floor, spot, hour, minute,
 * status, fee.
 */

// how to compare the fee
typedef enum {
    OP_EQ,
    OP_GT,
    OP_LT
} CompareOp;

// search values and flags showing which ones are used
typedef struct {
    int         use_id;      int         id;
    int         use_plate;   char        plate[PLATE_LEN];   /* part of plate */
    int         use_first;   char        first[NAME_LEN];    /* part of name */
    int         use_last;    char        last[NAME_LEN];
    int         use_type;    VehicleType type;
    int         use_floor;   int         floor;
    int         use_spot;    int         spot_number;
    int         use_hour;    int         hour;
    int         use_minute;  int         minute;
    int         use_status;  PayStatus   status;
    int         use_fee;     CompareOp   fee_op;  float fee;
} Filter;

// fields we can sort by
typedef enum {
    SORT_ID,
    SORT_PLATE,
    SORT_FIRST_NAME,
    SORT_LAST_NAME,
    SORT_TYPE,
    SORT_FLOOR,
    SORT_SPOT_NUMBER,
    SORT_HOUR,
    SORT_MINUTE,
    SORT_STATUS,
    SORT_FEE,
    SORT_FIELD_COUNT         /* always last */
} SortField;

/* filtering */

/* Clears the filter: no criteria are active. */
void filter_init(Filter *f);

/*
 * Activates one criterion. 'field' is one of the keys listed above
 * (case-insensitive) and 'value' is the text typed by the user.
 * For the fee, the value may start with '>' or '<' (e.g. ">5").
 * Returns 1 on success, 0 if the field name or the value is invalid.
 */
int filter_set_field(Filter *f, const char *field, const char *value);

/* Returns 1 if ticket *t satisfies every active criterion of *f. */
int ticket_matches(const ParkingTicket *t, const Filter *f);

/*
 * Finds all matching tickets. Returns a NEWLY ALLOCATED array with the
 * indexes of the matches (the caller must free() it) and stores how many
 * were found in *found. If nothing matches, returns NULL and *found = 0.
 * If memory runs out, returns NULL and *found = -1.
 */
int *search_tickets(const TicketList *list, const Filter *f, int *found);

/* sorting */

/* Converts a key like "plate" to a SortField. Returns 1 or 0. */
int  parse_sort_field(const char *key, SortField *out);

/* Short key ("plate") and human label ("Plate number") of a sort field. */
const char *sort_field_key(SortField field);
const char *sort_field_label(SortField field);

/* Sorts the list in place (stable insertion sort). */
void sort_tickets(TicketList *list, SortField field, int ascending);

#endif
