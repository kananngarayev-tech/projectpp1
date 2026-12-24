#ifndef TICKET_H
#define TICKET_H

/*
 * ticket.h - the data model of the parking system.
 *
 * One "item" of the project is a ParkingTicket: a car that is currently
 * parked in the mall. This file defines the structs/enums and the functions
 * that manage the dynamic list of tickets.
 */

/* Limits (used for array sizes AND for input validation) */
#define PLATE_LEN        16      /* up to 15 characters + \0 */
#define NAME_LEN         32      /* up to 31 characters + \0 */
#define MAX_FLOOR        5       /* the mall parking has floors 1..5 */
#define MAX_SPOT_NUMBER  50      /* every floor has spots 1..50 */
#define MAX_FEE          10000.0f

// kinds of vehicles
typedef enum {
    CAR = 0,
    SUV,
    MOTORCYCLE,
    TRUCK,
    VEHICLE_TYPE_COUNT           /* always last: equals the number of types */
} VehicleType;

// paid or not
typedef enum {
    UNPAID = 0,
    PAID,
    PAY_STATUS_COUNT             /* always last */
} PayStatus;

// owner first and last name
typedef struct {
    char first[NAME_LEN];
    char last[NAME_LEN];
} Name;

// where the car is parked
typedef struct {
    int floor;                   /* 1..MAX_FLOOR */
    int number;                  /* 1..MAX_SPOT_NUMBER */
} Spot;

// time the car came in
typedef struct {
    int hour;                    /* 0..23 */
    int minute;                  /* 0..59 */
} EntryTime;

// all information about one parked car
typedef struct {
    int         id;              /* unique, generated automatically */
    char        plate[PLATE_LEN];
    Name        owner;           /* nested struct */
    VehicleType type;            /* enum */
    Spot        spot;            /* nested struct */
    EntryTime   entry;           /* nested struct */
    PayStatus   status;          /* enum */
    float       fee;             /* in AZN */
} ParkingTicket;

// dynamic array of tickets
typedef struct {
    ParkingTicket *items;        /* heap array */
    int            count;        /* how many tickets are stored */
    int            capacity;     /* how many fit before next realloc */
} TicketList;

/* list management */
void list_init(TicketList *list);
void list_free(TicketList *list);

/* Adds a copy of *t to the end. Returns 1 on success, 0 if out of memory. */
int  list_add(TicketList *list, const ParkingTicket *t);

/* Removes the ticket at index (the rest shift left). Returns 1 or 0. */
int  list_remove_at(TicketList *list, int index);

/* Search helpers: return the index of the ticket, or -1 if not found. */
int  list_find_by_id(const TicketList *list, int id);
int  list_find_by_plate(const TicketList *list, const char *plate);
int  list_find_by_spot(const TicketList *list, int floor, int number);

/* Returns an unused ID (highest existing ID + 1, or 1 for an empty list). */
int  list_next_id(const TicketList *list);

/* enum <-> text */
const char *vehicle_type_name(VehicleType type);
const char *pay_status_name(PayStatus status);

/* Convert text (e.g. "suv") to an enum. Return 1 on success, 0 otherwise. */
int  parse_vehicle_type(const char *text, VehicleType *out);
int  parse_pay_status(const char *text, PayStatus *out);

/* printing */
void ticket_print_one(const ParkingTicket *t);   /* header + one row */
void ticket_print_all(const TicketList *list);   /* whole list as a table */

/* Prints only the tickets whose indexes are in indexes[0..n-1]. */
void ticket_print_matches(const TicketList *list, const int *indexes, int n);

#endif
