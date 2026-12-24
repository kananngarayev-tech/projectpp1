#include <stdio.h>
#include <string.h>

#include "storage.h"
#include "utils.h"

// checks that numbers from the file are in range
static int values_are_valid(const ParkingTicket *t, int type, int status)
{
    return t->id > 0 &&
           type >= 0 && type < VEHICLE_TYPE_COUNT &&
           status >= 0 && status < PAY_STATUS_COUNT &&
           t->spot.floor >= 1 && t->spot.floor <= MAX_FLOOR &&
           t->spot.number >= 1 && t->spot.number <= MAX_SPOT_NUMBER &&
           t->entry.hour >= 0 && t->entry.hour <= 23 &&
           t->entry.minute >= 0 && t->entry.minute <= 59 &&
           t->fee >= 0.0f;
}

// reads the file line by line and skips bad lines
int storage_load(TicketList *list, const char *filename)
{
    FILE *fp = fopen(filename, "r");
    char line[256];
    int line_number = 0;
    int loaded = 0;

    if (fp == NULL) {
        return 0;
    }

    while (fgets(line, sizeof line, fp) != NULL) {
        ParkingTicket t;
        int type, status;
        int fields;

        line_number++;
        trim_whitespace(line);
        if (line[0] == '\0') {
            continue;
        }

        memset(&t, 0, sizeof t);

        /* %15s / %31s limit the text so it can never overflow the arrays
         * (they must be PLATE_LEN-1 and NAME_LEN-1). */
        fields = sscanf(line, "%d %15s %31s %31s %d %d %d %d %d %d %f",
                        &t.id, t.plate, t.owner.first, t.owner.last,
                        &type, &t.spot.floor, &t.spot.number,
                        &t.entry.hour, &t.entry.minute, &status, &t.fee);

        if (fields != 11 || !values_are_valid(&t, type, status)) {
            fprintf(stderr, "Warning: line %d of %s is invalid and was skipped.\n",
                    line_number, filename);
            continue;
        }

        t.type = (VehicleType)type;
        t.status = (PayStatus)status;

        if (!list_add(list, &t)) {
            fclose(fp);
            return -1;
        }
        loaded++;
    }

    fclose(fp);
    return loaded;
}

// writes to a temp file first, then replaces the old file
int storage_save(const TicketList *list, const char *filename)
{
    char temp_name[256];
    FILE *fp;
    int i;
    int write_failed;

    snprintf(temp_name, sizeof temp_name, "%s.tmp", filename);

    fp = fopen(temp_name, "w");
    if (fp == NULL) {
        return 0;
    }

    for (i = 0; i < list->count; i++) {
        const ParkingTicket *t = &list->items[i];
        fprintf(fp, "%d %s %s %s %d %d %d %d %d %d %.2f\n",
                t->id, t->plate, t->owner.first, t->owner.last,
                (int)t->type, t->spot.floor, t->spot.number,
                t->entry.hour, t->entry.minute, (int)t->status, t->fee);
    }

    write_failed = ferror(fp);
    if (fclose(fp) != 0 || write_failed) {
        remove(temp_name);
        return 0;
    }

    if (rename(temp_name, filename) != 0) {
        /* on Windows rename fails if the file already exists */
        remove(filename);
        if (rename(temp_name, filename) != 0) {
            return 0;
        }
    }
    return 1;
}
