CC = gcc
CFLAGS = -Wall -Wextra -fsanitize=address -g

SRC = parsing.c execution.c command_line.c
OBJ = $(SRC:.c=.o)

all: minimake

minimake: $(OBJ)
	$(CC) $(CFLAGS) -o minimake $(OBJ)

clean:
	rm -f $(OBJ) minimake
