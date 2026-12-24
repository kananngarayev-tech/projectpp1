Mall Parking System

This is my term project for CSCI 1101 (Programming Principles I). It is a parking program for a shopping mall, written in C and used from the terminal.

When a car comes in, we create a ticket for it. A ticket has an ID, plate number, owner first and last name, vehicle type (Car, SUV, Motorcycle, Truck), floor and spot number, entry hour and minute, payment status and fee in AZN.


What the program can do

Add a ticket. The ID is given automatically. The program does not accept a plate that is already parked or a spot that is already taken. If the input is wrong, for example letters instead of a number, it asks again.

Search. You can search by one field or many fields at once. For example, all unpaid cars on floor 2. In the menu, press Enter to skip a field. For plate and names, a part of the word is enough.

Edit. You choose a ticket by its ID and change what you need.

Delete. You give the ID, the program shows the ticket and asks if you are sure.

Sort. You can sort by any field, ascending or descending.

Show all tickets and show how many there are.


How the program works

At the start it reads tickets.txt into an array in memory. The array grows when it gets full. Changes made in the menu are saved back to the file right away. If there is a broken line in the file, it is skipped with a warning.


Files

main.c - program starts here
ticket.c, ticket.h - ticket structs and the list of tickets
storage.c, storage.h - reading and writing the file
search.c, search.h - searching and sorting
input.c, input.h - reading and checking user input
menu.c, menu.h - the menu
cli.c, cli.h - commands typed in the terminal
utils.c, utils.h - small string and number functions
sample_tickets.txt - example data
Makefile - builds the program


How to run

make
./parking

Without make:
cc -Wall -Wextra -std=c11 *.c -o parking

To start with example data:
cp sample_tickets.txt tickets.txt

Commands without the menu:
./parking count
./parking list
./parking search floor 2 status unpaid
./parking sort fee desc
./parking delete 5
./parking help
