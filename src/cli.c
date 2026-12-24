#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cli.h"
#include "search.h"
#include "storage.h"
#include "utils.h"

// shows how to use the terminal commands
static void print_usage(const char *program)
{
    printf("Usage:\n");
    printf("  %s                                  open the interactive menu\n", program);
    printf("  %s count                            show the number of tickets\n", program);
    printf("  %s list                             show all tickets\n", program);
    printf("  %s search <field> <value> [...]     search (several pairs = filter)\n", program);
    printf("  %s sort <field> [asc|desc]          show tickets sorted by a field\n", program);
    printf("  %s delete <id>                      delete the ticket with this ID\n", program);
    printf("  %s help                             show this text\n", program);
    printf("\nFields: id plate first last type floor spot hour minute status fee\n");
    printf("Examples:\n");
    printf("  %s search first kamran\n", program);
    printf("  %s search floor 2 status unpaid fee \">3\"\n", program);
    printf("  %s sort fee desc\n", program);
}

// handles search with field and value pairs
static int command_search(const TicketList *list, int argc, char *argv[])
{
    Filter f;
    int found;
    int *matches;
    int i;

    /* After "search" we need at least one <field> <value> pair. */
    if (argc < 4 || (argc - 2) % 2 != 0) {
        fprintf(stderr, "Error: 'search' needs <field> <value> pairs.\n");
        return 1;
    }

    filter_init(&f);
    for (i = 2; i + 1 < argc; i += 2) {
        if (!filter_set_field(&f, argv[i], argv[i + 1])) {
            fprintf(stderr, "Error: invalid field or value: %s %s\n",
                    argv[i], argv[i + 1]);
            return 1;
        }
    }

    matches = search_tickets(list, &f, &found);
    if (found < 0) {
        fprintf(stderr, "Error: not enough memory.\n");
        return 1;
    }
    ticket_print_matches(list, matches, found);
    free(matches);
    return 0;
}

// sorts and prints, does not save
static int command_sort(TicketList *list, int argc, char *argv[])
{
    SortField field;
    int ascending = 1;

    if (argc < 3 || argc > 4) {
        fprintf(stderr, "Error: usage is 'sort <field> [asc|desc]'.\n");
        return 1;
    }
    if (!parse_sort_field(argv[2], &field)) {
        fprintf(stderr, "Error: unknown field '%s'.\n", argv[2]);
        return 1;
    }
    if (argc == 4) {
        if (equals_ignore_case(argv[3], "desc")) {
            ascending = 0;
        } else if (!equals_ignore_case(argv[3], "asc")) {
            fprintf(stderr, "Error: order must be 'asc' or 'desc'.\n");
            return 1;
        }
    }

    /* Only sorts in memory for display; the file is not changed here. */
    sort_tickets(list, field, ascending);
    ticket_print_all(list);
    return 0;
}

// deletes by id and saves
static int command_delete(TicketList *list, int argc, char *argv[])
{
    int id, index;

    if (argc != 3 || !parse_int(argv[2], &id)) {
        fprintf(stderr, "Error: usage is 'delete <id>' with a whole number.\n");
        return 1;
    }

    index = list_find_by_id(list, id);
    if (index == -1) {
        fprintf(stderr, "Error: there is no ticket with ID %d.\n", id);
        return 1;
    }

    list_remove_at(list, index);
    if (!storage_save(list, DATA_FILE)) {
        fprintf(stderr, "Error: could not write %s.\n", DATA_FILE);
        return 1;
    }
    printf("Ticket %d deleted.\n", id);
    return 0;
}

// checks which command was typed and runs it
int run_command_line(TicketList *list, int argc, char *argv[])
{
    const char *command = argv[1];

    if (equals_ignore_case(command, "count")) {
        printf("Total tickets stored: %d\n", list->count);
        return 0;
    }
    if (equals_ignore_case(command, "list")) {
        ticket_print_all(list);
        return 0;
    }
    if (equals_ignore_case(command, "search")) {
        return command_search(list, argc, argv);
    }
    if (equals_ignore_case(command, "sort")) {
        return command_sort(list, argc, argv);
    }
    if (equals_ignore_case(command, "delete")) {
        return command_delete(list, argc, argv);
    }
    if (equals_ignore_case(command, "help") ||
        equals_ignore_case(command, "--help") ||
        equals_ignore_case(command, "-h")) {
        print_usage(argv[0]);
        return 0;
    }

    fprintf(stderr, "Error: unknown command '%s'.\n\n", command);
    print_usage(argv[0]);
    return 1;
}
