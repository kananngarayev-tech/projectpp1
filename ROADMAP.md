Roadmap

Development plan for the Mall Parking System, a command-line program in C for the CSCI 1101 term project. The project is built bottom-up: first the data model, then the logic that works on it, and last the user interface. Each stage ends with something that compiles and can be tested.

1. Overview

Project: Parking System (in a Shopping Mall)
Language: C (C11), compiled with -Wall -Wextra
Interface: Interactive menu and command-line arguments
Storage: Plain text file, one ticket per line
Item: ParkingTicket with 8 attributes (11 searchable fields)

2. How the system works

The program is used by a parking operator at the entrance of the mall car park. Every car that is inside the car park has one ticket.

1. A car enters. The operator creates a ticket: plate number, owner name, vehicle type, parking spot (floor and number), entry time, payment status and fee. The ID is generated automatically.
2. Finding a car. The operator searches by any field or any combination of fields, for example "all unpaid cars on floor 2".
3. Changing data. When the driver pays, the operator finds the ticket by its ID and marks it as paid. A wrong spot or name can be corrected the same way.
4. A car leaves. The ticket is deleted, which frees the spot.
5. Overview. The operator can sort the tickets by any field and see how many cars are parked right now.
6. Persistence. Every change is written to the data file immediately, so nothing is lost when the program closes.

Rules enforced by the program:

- The same plate cannot be parked twice.
- A spot (floor and number) can hold only one car.
- Numbers must be numbers, names must be letters, and values must be inside their allowed range.
- Editing or deleting a ticket that does not exist is refused.

3. Design decisions

Fixed-size char arrays for text: Avoids many pointer bugs; sizes are set by #define constants
One dynamic array (malloc / realloc): Grows as needed; covers arrays, pointers and dynamic memory
Capacity doubles when full: Few realloc calls; simple to explain
Auto-generated unique ID: The user cannot enter a duplicate or invalid ID
Text file, one ticket per line: Easy to read, edit and debug by hand
Save after every change: No data loss if the program is closed or crashes
Save to a temporary file, then rename: A failure while saving cannot destroy the old data
fgets and strtol instead of scanf: No stuck input and no buffer overflow
Search returns an array of indexes: Results point to the original tickets; no copies
Filter struct with one flag per field: Any combination of fields works without extra code
Insertion sort: Simple, stable, and easy to explain

4. Architecture

main.c loads the data, then calls cli.c (commands) or menu.c (menu). The menu uses input, search, storage and ticket. input uses utils.

ticket: Structs, enums, the dynamic list, printing
utils: String and number helpers
input: Safe keyboard input and validation
storage: Loading and saving the data file
search: Filtering and sorting
menu: Interactive menu
cli: Command-line arguments
main.c: Loads data, then runs the CLI or the menu

Data model

ParkingTicket
id        int            unique, automatic
plate     char[16]
owner     Name           nested struct: first, last
type      VehicleType    enum: Car, SUV, Motorcycle, Truck
spot      Spot           nested struct: floor, number
entry     EntryTime      nested struct: hour, minute
status    PayStatus      enum: Unpaid, Paid
fee       float          in AZN

Searchable and sortable fields (11): id, plate, first, last, type, floor, spot, hour, minute, status, fee.

Data file format

id plate first last type floor spot hour minute status fee
3 10-AB-123 Kamran Aliyev 0 2 14 13 45 1 4.50

type and status are stored as the numeric enum values.

5. Development stages

Each stage lists what is built, the key idea behind it, how to check it,. A stage is finished when the code compiles without warnings and the check passes.

Stage 1. Data model (ticket.h)

- Include guard and size limits (PLATE_LEN, NAME_LEN, MAX_FLOOR, MAX_SPOT_NUMBER, MAX_FEE)
- Enums VehicleType and PayStatus, each with a _COUNT value at the end
- Nested structs Name, Spot, EntryTime
- Struct ParkingTicket with 8 attributes
- Struct TicketList with items, count, capacity

Key ideas: an include guard prevents double definition; the _COUNT value gives the number of enum options; a nested struct counts as one attribute.

Check: cc -Wall -Wextra -c on a .c file that includes the header compiles cleanly.

Stage 2. Dynamic list (ticket.c)

- list_init and list_free
- list_add: grows with realloc, capacity starts at 4 and doubles
- list_remove_at: shifts the tail left with memmove
- list_find_by_id, list_find_by_plate, list_find_by_spot: return the index or -1
- list_next_id: highest ID plus one

Key ideas: realloc can fail, so the result goes into a temporary pointer first; indexes stay valid because the data lives in one array.

Check: a temporary main.c adds 10 tickets, removes one, and finds tickets by ID. Run it with -fsanitize=address to confirm there are no leaks.

Stage 3. Names and printing (ticket.c)

- Name arrays and vehicle_type_name, pay_status_name
- parse_vehicle_type, parse_pay_status
- print_header, print_row, ticket_print_one, ticket_print_all, ticket_print_matches

Key ideas: the enum value is used as the array index; nested fields are formatted into short strings (F2-14, 13:45) before printing.

Check: the temporary main.c prints a table with aligned columns.

Stage 4. Helpers (utils.h, utils.c)

- trim_whitespace
- parse_int, parse_float: accept only a complete valid number
- to_upper_str, compare_ignore_case, equals_ignore_case, contains_ignore_case
- is_valid_name, is_valid_plate

Key ideas: strtol with endptr detects trailing characters (12abc); characters passed to <ctype.h> functions are cast to unsigned char.

Check: parse_int("12") succeeds; "12abc", "" and "abc" fail; contains_ignore_case("10-AB-123", "ab") is true.

Stage 5. Keyboard input (input.h, input.c)

- read_line: fgets, removes \n, discards the rest of an over-long line, exits cleanly on end of input
- read_int, read_float: repeat until the value is valid and inside the range
- read_name, read_plate: validate characters and length
- read_vehicle_type, read_pay_status, read_yes_no

Key idea: the rest of the program never receives bad data, because every read function loops until the input is valid.

Check: type letters, negative numbers, empty lines and very long lines; each one gets an error message and a new prompt.

Stage 6. File storage (storage.h, storage.c)

- storage_save: write tickets.txt.tmp, check for errors, then rename
- values_are_valid: range checks for every loaded field
- storage_load: fgets and sscanf per line; a missing file means an empty list; bad lines are skipped with a warning

Key ideas: %15s and %31s limit the text read, so the arrays cannot overflow; the file is replaced only after it was written completely.

Check: save, close, load, and compare the tickets. Edit the file by hand to contain a bad line and confirm that the warning appears and the other lines still load.

Stage 7. Menu, Add and Count (menu.h, menu.c, main.c)

- save_or_warn
- ask_unique_plate and ask_free_spot (duplicate checks; the ticket being edited is ignored)
- action_add
- print_menu, run_menu: Add, Show all, Count, Exit
- main.c: load, run, free

Check: add tickets, close the program, open it again, and confirm that the data is still there. Try a duplicate plate and an occupied spot.

Stage 8. Search and filter (search.h, search.c, menu.c)

- Filter struct: a use_ flag and a value for each of the 11 fields
- filter_init
- filter_set_field: validates one field and value; fee accepts >, < or equal
- ticket_matches: a ticket must satisfy every active criterion
- search_tickets: returns an allocated array of matching indexes
- build_filter, action_search: Enter skips a field

Key ideas: text fields match any part of the text, ignoring case; numbers and enums match exactly; the caller frees the array returned by search_tickets.

Check: search each of the 11 fields alone, then combinations (floor 2 and status unpaid and fee >3). Search for something that does not exist.

Stage 9. Edit and delete (menu.c)

- action_edit: find by ID, show the ticket, change any field, save after each change
- action_delete: delete by ID or search first, ask for confirmation, then remove and save

Check: edit every field once; give a plate that already exists; edit or delete an ID that does not exist; answer n to the confirmation.

Stage 10. Sorting (search.c, menu.c)

- Sort field keys and labels, parse_sort_field
- compare_tickets: one comparison per field
- sort_tickets: insertion sort, ascending or descending
- action_sort

Check: sort by each of the 11 fields in both directions and compare with the expected order.

Stage 11. Command-line arguments (cli.h, cli.c)

- print_usage
- command_search: any number of field value pairs
- command_sort: field and optional asc or desc
- command_delete: by ID
- run_command_line: count, list, search, sort, delete, help; unknown commands print the usage and return 1

Key ideas: argv[1] is the command; errors go to stderr; the exit code is 0 on success and 1 on error; > must be quoted in the terminal (fee ">3").

Check: run every command with correct and with wrong arguments.

Stage 12. Documentation and cleanup

- Makefile
- README.md: description, features, build, usage, CLI examples, file format
- sample_tickets.txt
- Review comments: every file and every function explains what it does, its parameters and its return value
- Run the full testing checklist below
- Clone the repository into a new folder and build it from scratch

6. Testing checklist

Create
- A valid ticket is added and shows up in the list
- Letters in a number field are rejected
- Out-of-range hour, minute, floor, spot and fee are rejected
- A name with digits or spaces is rejected
- A duplicate plate is rejected
- An occupied spot is rejected

Search and filter
- Each of the 11 fields works alone
- Text search matches part of the text, ignoring case
- Fee works with 5, >5 and <5
- Combinations of 2, 3 and more fields work
- No match prints a clear message

Edit and delete
- Every field can be edited and the change is saved
- Editing keeps the same plate and spot without a false "already taken" error
- A missing ID gives an error for both edit and delete
- Delete asks for confirmation; n cancels

Sort and count
- Each of the 11 fields sorts ascending and descending
- Count is correct after add and delete

Files
- Data survives closing and reopening
- A missing data file starts an empty list
- A corrupted line is skipped with a warning

Command line
- count, list, search, sort, delete, help work
- Wrong arguments give an error and a non-zero exit code

Memory
- Build with -fsanitize=address,undefined, run the tests, and confirm there are no errors or leaks

7. Requirement coverage

At least 6 attributes: ParkingTicket has 8
Nested struct: Name, Spot, EntryTime in ticket.h
Structs and enumerations: ticket.h
Arrays: char arrays, TicketList.items, name tables
Pointers: -> access, ParkingTicket *t, out-parameters, index arrays
Dynamic memory: list_add (realloc), search_tickets (malloc), list_free
File I/O: storage.c
At least two libraries: ticket, utils, input, storage, search, menu, cli
Command-line arguments: cli.c (count, list, search, sort, delete)
Top-down design: main calls run_menu or run_command_line, which call small functions
Comments: Every file and function
Create, Search, Edit, Delete, Sort, Count: menu.c and cli.c
Filtering by any combination: Filter and ticket_matches
Error control: input.c, storage.c, duplicate and range checks
