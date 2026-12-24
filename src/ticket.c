#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ticket.h"
#include "utils.h"

/* Text for every enum value. The array index IS the enum value. */
static const char *VEHICLE_NAMES[VEHICLE_TYPE_COUNT] = {
    "Car", "SUV", "Motorcycle", "Truck"
};
static const char *STATUS_NAMES[PAY_STATUS_COUNT] = {
    "Unpaid", "Paid"
};

// makes an empty list
void list_init(TicketList *list)
{
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

// frees the array and resets the list
void list_free(TicketList *list)
{
    free(list->items);
    list_init(list);
}

// adds a ticket, doubles the array size when it is full
int list_add(TicketList *list, const ParkingTicket *t)
{
    /* No room left? Double the capacity (start with 4). */
    if (list->count == list->capacity) {
        int new_capacity = (list->capacity == 0) ? 4 : list->capacity * 2;
        ParkingTicket *bigger =
            realloc(list->items, (size_t)new_capacity * sizeof(ParkingTicket));

        if (bigger == NULL) {
            return 0;
        }
        list->items = bigger;
        list->capacity = new_capacity;
    }

    list->items[list->count] = *t;
    list->count++;
    return 1;
}

// removes one ticket and shifts the rest to the left
int list_remove_at(TicketList *list, int index)
{
    if (index < 0 || index >= list->count) {
        return 0;
    }

    /* shift everything after index one place to the left */
    memmove(&list->items[index], &list->items[index + 1],
            (size_t)(list->count - index - 1) * sizeof(ParkingTicket));
    list->count--;
    return 1;
}

// returns the index of the ticket with this id, -1 if none
int list_find_by_id(const TicketList *list, int id)
{
    int i;
    for (i = 0; i < list->count; i++) {
        if (list->items[i].id == id) {
            return i;
        }
    }
    return -1;
}

// looks for a plate, ignoring upper/lower case
int list_find_by_plate(const TicketList *list, const char *plate)
{
    int i;
    for (i = 0; i < list->count; i++) {
        if (equals_ignore_case(list->items[i].plate, plate)) {
            return i;
        }
    }
    return -1;
}

// checks which ticket is in this floor and spot
int list_find_by_spot(const TicketList *list, int floor, int number)
{
    int i;
    for (i = 0; i < list->count; i++) {
        if (list->items[i].spot.floor == floor &&
            list->items[i].spot.number == number) {
            return i;
        }
    }
    return -1;
}

// biggest id plus one
int list_next_id(const TicketList *list)
{
    int i;
    int max_id = 0;
    for (i = 0; i < list->count; i++) {
        if (list->items[i].id > max_id) {
            max_id = list->items[i].id;
        }
    }
    return max_id + 1;
}

// turns the vehicle enum into text
const char *vehicle_type_name(VehicleType type)
{
    if (type < 0 || type >= VEHICLE_TYPE_COUNT) {
        return "?";
    }
    return VEHICLE_NAMES[type];
}

// turns the payment enum into text
const char *pay_status_name(PayStatus status)
{
    if (status < 0 || status >= PAY_STATUS_COUNT) {
        return "?";
    }
    return STATUS_NAMES[status];
}

// turns text like "suv" into the enum
int parse_vehicle_type(const char *text, VehicleType *out)
{
    int i;
    for (i = 0; i < VEHICLE_TYPE_COUNT; i++) {
        if (equals_ignore_case(text, VEHICLE_NAMES[i])) {
            *out = (VehicleType)i;
            return 1;
        }
    }
    return 0;
}

// turns "paid" or "unpaid" into the enum
int parse_pay_status(const char *text, PayStatus *out)
{
    int i;
    for (i = 0; i < PAY_STATUS_COUNT; i++) {
        if (equals_ignore_case(text, STATUS_NAMES[i])) {
            *out = (PayStatus)i;
            return 1;
        }
    }
    return 0;
}

// prints the column titles of the table
static void print_header(void)
{
    printf("%-4s %-12s %-24s %-11s %-7s %-6s %-7s %10s\n",
           "ID", "Plate", "Owner", "Type", "Spot", "Entry", "Status", "Fee (AZN)");
    printf("---------------------------------------------------------------------------------------\n");
}

// prints one ticket as a table row
static void print_row(const ParkingTicket *t)
{
    char owner[2 * NAME_LEN];
    char spot[16];
    char entry[8];

    /* Build the text of the nested structs first, then print the row. */
    snprintf(owner, sizeof owner, "%s %s", t->owner.first, t->owner.last);
    snprintf(spot, sizeof spot, "F%d-%d", t->spot.floor, t->spot.number);
    snprintf(entry, sizeof entry, "%02d:%02d", t->entry.hour, t->entry.minute);

    printf("%-4d %-12s %-24s %-11s %-7s %-6s %-7s %10.2f\n",
           t->id, t->plate, owner, vehicle_type_name(t->type),
           spot, entry, pay_status_name(t->status), t->fee);
}

// prints a single ticket with titles
void ticket_print_one(const ParkingTicket *t)
{
    print_header();
    print_row(t);
}

// prints every ticket and the total
void ticket_print_all(const TicketList *list)
{
    int i;

    if (list->count == 0) {
        printf("No tickets stored.\n");
        return;
    }
    print_header();
    for (i = 0; i < list->count; i++) {
        print_row(&list->items[i]);
    }
    printf("Total: %d ticket(s)\n", list->count);
}

// prints only the tickets found by search
void ticket_print_matches(const TicketList *list, const int *indexes, int n)
{
    int i;

    if (n <= 0) {
        printf("No tickets matched.\n");
        return;
    }
    print_header();
    for (i = 0; i < n; i++) {
        print_row(&list->items[indexes[i]]);
    }
    printf("Found: %d ticket(s)\n", n);
}
