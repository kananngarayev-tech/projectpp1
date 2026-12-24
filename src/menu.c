#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "menu.h"
#include "input.h"
#include "search.h"
#include "storage.h"
#include "ticket.h"

/* small helpers */

// saves and prints a warning if it fails
static void save_or_warn(const TicketList *list)
{
    if (!storage_save(list, DATA_FILE)) {
        printf("  Warning: could not write %s - your latest changes are NOT saved!\n",
               DATA_FILE);
    }
}

// asks again if the car is already parked
static void ask_unique_plate(const TicketList *list, char *plate, size_t size,
                             int ignore_index)
{
    char candidate[PLATE_LEN];

    for (;;) {
        int found;

        read_plate("Plate number (e.g. 10-AB-123): ", candidate, sizeof candidate);
        found = list_find_by_plate(list, candidate);

        if (found == -1 || found == ignore_index) {
            snprintf(plate, size, "%s", candidate);
            return;
        }
        printf("  Error: this car is already parked (ticket ID %d).\n",
               list->items[found].id);
    }
}

// asks again if the spot is taken
static void ask_free_spot(const TicketList *list, Spot *spot, int ignore_index)
{
    for (;;) {
        int floor  = read_int("Floor (1-5): ", 1, MAX_FLOOR);
        int number = read_int("Spot number (1-50): ", 1, MAX_SPOT_NUMBER);
        int found  = list_find_by_spot(list, floor, number);

        if (found == -1 || found == ignore_index) {
            spot->floor = floor;
            spot->number = number;
            return;
        }
        printf("  Error: spot F%d-%d is already taken. Choose another one.\n",
               floor, number);
    }
}

/* search / filter */

// questions asked in the search menu
static const struct {
    const char *key;
    const char *label;
} FILTER_QUESTIONS[] = {
    { "id",     "Ticket ID" },
    { "plate",  "Plate number (a part of it is enough)" },
    { "first",  "Owner first name (a part of it is enough)" },
    { "last",   "Owner last name (a part of it is enough)" },
    { "type",   "Vehicle type (Car / SUV / Motorcycle / Truck)" },
    { "floor",  "Floor" },
    { "spot",   "Spot number" },
    { "hour",   "Entry hour" },
    { "minute", "Entry minute" },
    { "status", "Payment status (Paid / Unpaid)" },
    { "fee",    "Fee (examples: 5   >5   <5)" }
};

// asks every field, Enter skips it
static void build_filter(Filter *f)
{
    size_t count = sizeof FILTER_QUESTIONS / sizeof FILTER_QUESTIONS[0];
    size_t i;

    filter_init(f);
    printf("\nType a value for every field you want to search by.\n");
    printf("Just press Enter to skip a field.\n");

    for (i = 0; i < count; i++) {
        char prompt[INPUT_BUF_SIZE];
        char answer[INPUT_BUF_SIZE];

        snprintf(prompt, sizeof prompt, "  %s: ", FILTER_QUESTIONS[i].label);

        for (;;) {
            read_line(prompt, answer, sizeof answer);
            if (answer[0] == '\0') {
                break;
            }
            if (filter_set_field(f, FILTER_QUESTIONS[i].key, answer)) {
                break;
            }
            printf("  Error: invalid value for this field, try again.\n");
        }
    }
}

// searches and prints the results
static void action_search(const TicketList *list)
{
    Filter f;
    int found;
    int *matches;

    build_filter(&f);
    matches = search_tickets(list, &f, &found);

    if (found < 0) {
        printf("Error: not enough memory.\n");
        return;
    }
    printf("\n");
    ticket_print_matches(list, matches, found);
    free(matches);
}

// collects data for a new ticket and saves it
static void action_add(TicketList *list)
{
    ParkingTicket t;

    memset(&t, 0, sizeof t);
    t.id = list_next_id(list);
    printf("\n--- New ticket (ID %d) ---\n", t.id);

    ask_unique_plate(list, t.plate, sizeof t.plate, -1);
    read_name("Owner first name: ", t.owner.first, sizeof t.owner.first);
    read_name("Owner last name: ", t.owner.last, sizeof t.owner.last);
    t.type = read_vehicle_type();
    ask_free_spot(list, &t.spot, -1);
    t.entry.hour = read_int("Entry hour (0-23): ", 0, 23);
    t.entry.minute = read_int("Entry minute (0-59): ", 0, 59);
    t.status = read_pay_status();
    t.fee = read_float("Fee in AZN: ", 0.0f, MAX_FEE);

    if (!list_add(list, &t)) {
        printf("Error: not enough memory, the ticket was not added.\n");
        return;
    }
    save_or_warn(list);
    printf("\nTicket added:\n");
    ticket_print_one(&t);
}

// changes fields of one ticket until user picks 0
static void action_edit(TicketList *list)
{
    int id = read_int("Enter the ID of the ticket to edit: ", 1, INT_MAX);
    int index = list_find_by_id(list, id);
    ParkingTicket *t;
    int choice;

    if (index == -1) {
        printf("  Error: there is no ticket with ID %d.\n", id);
        return;
    }

    t = &list->items[index];

    do {
        printf("\nCurrent data:\n");
        ticket_print_one(t);
        printf("\nWhat do you want to change?\n");
        printf("  1. Plate number\n");
        printf("  2. Owner name\n");
        printf("  3. Vehicle type\n");
        printf("  4. Parking spot\n");
        printf("  5. Entry time\n");
        printf("  6. Payment status\n");
        printf("  7. Fee\n");
        printf("  0. Done\n");
        choice = read_int("Choice: ", 0, 7);

        switch (choice) {
        case 1:
            ask_unique_plate(list, t->plate, sizeof t->plate, index);
            break;
        case 2:
            read_name("New first name: ", t->owner.first, sizeof t->owner.first);
            read_name("New last name: ", t->owner.last, sizeof t->owner.last);
            break;
        case 3:
            t->type = read_vehicle_type();
            break;
        case 4:
            ask_free_spot(list, &t->spot, index);
            break;
        case 5:
            t->entry.hour = read_int("New entry hour (0-23): ", 0, 23);
            t->entry.minute = read_int("New entry minute (0-59): ", 0, 59);
            break;
        case 6:
            t->status = read_pay_status();
            break;
        case 7:
            t->fee = read_float("New fee in AZN: ", 0.0f, MAX_FEE);
            break;
        default:
            break;
        }

        if (choice != 0) {
            save_or_warn(list);
            printf("  Saved.\n");
        }
    } while (choice != 0);
}

// deletes a ticket after confirmation
static void action_delete(TicketList *list)
{
    int id = read_int("Enter the ID of the ticket to delete (0 = search first): ",
                      0, INT_MAX);
    int index;

    if (id == 0) {
        /* Let the user find the ticket with a normal search, then ask again. */
        action_search(list);
        id = read_int("Enter the ID of the ticket to delete (0 = cancel): ",
                      0, INT_MAX);
        if (id == 0) {
            printf("Cancelled.\n");
            return;
        }
    }

    index = list_find_by_id(list, id);
    if (index == -1) {
        printf("  Error: there is no ticket with ID %d. Nothing was deleted.\n", id);
        return;
    }

    printf("\n");
    ticket_print_one(&list->items[index]);
    if (!read_yes_no("Really delete this ticket? (y/n): ")) {
        printf("Cancelled.\n");
        return;
    }

    list_remove_at(list, index);
    save_or_warn(list);
    printf("Ticket %d deleted.\n", id);
}

// sorts by the chosen field and saves the new order
static void action_sort(TicketList *list)
{
    int i, field, order;

    printf("\nSort by:\n");
    for (i = 0; i < SORT_FIELD_COUNT; i++) {
        printf("  %2d. %s\n", i + 1, sort_field_label((SortField)i));
    }
    field = read_int("Field number: ", 1, SORT_FIELD_COUNT) - 1;
    order = read_int("1 = ascending, 2 = descending: ", 1, 2);

    sort_tickets(list, (SortField)field, order == 1);
    save_or_warn(list);

    printf("\n");
    ticket_print_all(list);
}

// shows the main menu
static void print_menu(void)
{
    printf("\n========== Mall Parking System ==========\n");
    printf("  1. Add a new ticket\n");
    printf("  2. Search / filter tickets\n");
    printf("  3. Edit a ticket\n");
    printf("  4. Delete a ticket\n");
    printf("  5. Sort tickets\n");
    printf("  6. Show all tickets\n");
    printf("  7. Show number of tickets\n");
    printf("  8. Exit\n");
}

// main menu loop, runs until Exit
int run_menu(TicketList *list)
{
    int choice;

    do {
        print_menu();
        choice = read_int("Your choice: ", 1, 8);

        switch (choice) {
        case 1: action_add(list);                              break;
        case 2: action_search(list);                           break;
        case 3: action_edit(list);                             break;
        case 4: action_delete(list);                           break;
        case 5: action_sort(list);                             break;
        case 6: printf("\n"); ticket_print_all(list);          break;
        case 7: printf("\nTotal tickets stored: %d\n", list->count); break;
        default:                                               break;
        }
    } while (choice != 8);

    printf("Goodbye!\n");
    return 0;
}
