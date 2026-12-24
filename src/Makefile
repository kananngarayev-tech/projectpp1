# Build the project with:  make
# Remove build files with: make clean

CC      = cc
CFLAGS  = -Wall -Wextra -std=c11
TARGET  = parking
SOURCES = main.c ticket.c storage.c search.c input.c menu.c cli.c utils.c

$(TARGET): $(SOURCES) $(wildcard *.h)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) tickets.txt.tmp

.PHONY: clean
