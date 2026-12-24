#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "search.h"
#include "utils.h"

// turns off all search conditions
void filter_init(Filter *f)
{
    memset(f, 0, sizeof *f);
}

// copies the text only if it is not empty and fits
static int copy_text(char *dest, size_t size, const char *value)
{
    if (value[0] == '\0' || strlen(value) >= size) {
        return 0;
    }
    snprintf(dest, size, "%s", value);
    return 1;
}

// sets one search condition from a field name and value
int filter_set_field(Filter *f, const char *field, const char *value)
{
    if (equals_ignore_case(field, "id")) {
        if (!parse_int(value, &f->id)) return 0;
        f->use_id = 1;
    } else if (equals_ignore_case(field, "plate")) {
        if (!copy_text(f->plate, sizeof f->plate, value)) return 0;
        f->use_plate = 1;
    } else if (equals_ignore_case(field, "first")) {
        if (!copy_text(f->first, sizeof f->first, value)) return 0;
        f->use_first = 1;
    } else if (equals_ignore_case(field, "last")) {
        if (!copy_text(f->last, sizeof f->last, value)) return 0;
        f->use_last = 1;
    } else if (equals_ignore_case(field, "type")) {
        if (!parse_vehicle_type(value, &f->type)) return 0;
        f->use_type = 1;
    } else if (equals_ignore_case(field, "floor")) {
        if (!parse_int(value, &f->floor)) return 0;
        f->use_floor = 1;
    } else if (equals_ignore_case(field, "spot")) {
        if (!parse_int(value, &f->spot_number)) return 0;
        f->use_spot = 1;
    } else if (equals_ignore_case(field, "hour")) {
        if (!parse_int(value, &f->hour)) return 0;
        f->use_hour = 1;
    } else if (equals_ignore_case(field, "minute")) {
        if (!parse_int(value, &f->minute)) return 0;
        f->use_minute = 1;
    } else if (equals_ignore_case(field, "status")) {
        if (!parse_pay_status(value, &f->status)) return 0;
        f->use_status = 1;
    } else if (equals_ignore_case(field, "fee")) {
        CompareOp op = OP_EQ;
        float number;

        /* An optional > or < in front of the number chooses the operator */
        if (value[0] == '>') {
            op = OP_GT;
            value++;
        } else if (value[0] == '<') {
            op = OP_LT;
            value++;
        }
        if (!parse_float(value, &number)) return 0;
        f->fee_op = op;
        f->fee = number;
        f->use_fee = 1;
    } else {
        return 0;
    }
    return 1;
}

// returns 1 only if the ticket passes all active conditions
int ticket_matches(const ParkingTicket *t, const Filter *f)
{
    /* Every check below rejects the ticket as soon as one active criterion fails. */
    if (f->use_id && t->id != f->id) return 0;
    if (f->use_plate && !contains_ignore_case(t->plate, f->plate)) return 0;
    if (f->use_first && !contains_ignore_case(t->owner.first, f->first)) return 0;
    if (f->use_last && !contains_ignore_case(t->owner.last, f->last)) return 0;
    if (f->use_type && t->type != f->type) return 0;
    if (f->use_floor && t->spot.floor != f->floor) return 0;
    if (f->use_spot && t->spot.number != f->spot_number) return 0;
    if (f->use_hour && t->entry.hour != f->hour) return 0;
    if (f->use_minute && t->entry.minute != f->minute) return 0;
    if (f->use_status && t->status != f->status) return 0;

    if (f->use_fee) {
        float diff = t->fee - f->fee;
        if (diff < 0) diff = -diff;

        switch (f->fee_op) {
        case OP_GT: if (!(t->fee > f->fee)) return 0; break;
        case OP_LT: if (!(t->fee < f->fee)) return 0; break;
        default:    if (diff > 0.005f) return 0;      break;
        }
    }
    return 1;
}

// returns indexes of matching tickets, caller must free them
int *search_tickets(const TicketList *list, const Filter *f, int *found)
{
    int *indexes;
    int i, n = 0;

    *found = 0;
    if (list->count == 0) {
        return NULL;
    }

    /* Worst case: every ticket matches, so allocate room for all of them. */
    indexes = malloc((size_t)list->count * sizeof(int));
    if (indexes == NULL) {
        *found = -1;
        return NULL;
    }

    for (i = 0; i < list->count; i++) {
        if (ticket_matches(&list->items[i], f)) {
            indexes[n++] = i;
        }
    }

    if (n == 0) {
        free(indexes);
        return NULL;
    }
    *found = n;
    return indexes;
}

/* sorting */

static const char *SORT_KEYS[SORT_FIELD_COUNT] = {
    "id", "plate", "first", "last", "type", "floor",
    "spot", "hour", "minute", "status", "fee"
};

static const char *SORT_LABELS[SORT_FIELD_COUNT] = {
    "ID", "Plate number", "Owner first name", "Owner last name",
    "Vehicle type", "Floor", "Spot number", "Entry hour",
    "Entry minute", "Payment status", "Fee"
};

// finds which field the user wants to sort by
int parse_sort_field(const char *key, SortField *out)
{
    int i;
    for (i = 0; i < SORT_FIELD_COUNT; i++) {
        if (equals_ignore_case(key, SORT_KEYS[i])) {
            *out = (SortField)i;
            return 1;
        }
    }
    return 0;
}

// short name of the field, used in the terminal
const char *sort_field_key(SortField field)
{
    return SORT_KEYS[field];
}

// readable name of the field, used in the menu
const char *sort_field_label(SortField field)
{
    return SORT_LABELS[field];
}

// returns -1, 0 or 1 for two ints
static int compare_int(int a, int b)
{
    return (a > b) - (a < b);
}

// same thing for floats
static int compare_float(float a, float b)
{
    return (a > b) - (a < b);
}

// compares two tickets by the chosen field
static int compare_tickets(const ParkingTicket *a, const ParkingTicket *b,
                           SortField field)
{
    switch (field) {
    case SORT_ID:          return compare_int(a->id, b->id);
    case SORT_PLATE:       return compare_ignore_case(a->plate, b->plate);
    case SORT_FIRST_NAME:  return compare_ignore_case(a->owner.first, b->owner.first);
    case SORT_LAST_NAME:   return compare_ignore_case(a->owner.last, b->owner.last);
    case SORT_TYPE:        return compare_int(a->type, b->type);
    case SORT_FLOOR:       return compare_int(a->spot.floor, b->spot.floor);
    case SORT_SPOT_NUMBER: return compare_int(a->spot.number, b->spot.number);
    case SORT_HOUR:        return compare_int(a->entry.hour, b->entry.hour);
    case SORT_MINUTE:      return compare_int(a->entry.minute, b->entry.minute);
    case SORT_STATUS:      return compare_int(a->status, b->status);
    case SORT_FEE:         return compare_float(a->fee, b->fee);
    default:               return 0;
    }
}

// insertion sort, direction -1 gives descending order
void sort_tickets(TicketList *list, SortField field, int ascending)
{
    int direction = ascending ? 1 : -1;
    int i, j;

    /* Insertion sort: take ticket i and move it left until it is in place. */
    for (i = 1; i < list->count; i++) {
        ParkingTicket key = list->items[i];
        j = i - 1;

        while (j >= 0 &&
               compare_tickets(&list->items[j], &key, field) * direction > 0) {
            list->items[j + 1] = list->items[j];
            j--;
        }
        list->items[j + 1] = key;
    }
}
