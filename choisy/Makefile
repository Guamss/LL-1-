CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
SRC     = $(wildcard *.c)
OBJ     = $(SRC:%.c=build/%.o)
EXEC    = LL

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

build/%.o: %.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build

fclean: clean
	rm -f $(EXEC)

re: fclean all

.PHONY: all clean fclean re
