CC = gcc
CFLAGS = -Wall -Wextra -O2
SRC = main.c input.c setup.c render.c update.c utils.c
OBJ = $(SRC:.c=.o)
TARGET = jnake

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
