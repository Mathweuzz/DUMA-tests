# Makefile — DUMA test suite (C99 estrito)
CC      := gcc
CFLAGS  := -std=c99 -g -O0 -Wall -Wextra -pedantic-errors \
           -Werror=implicit-function-declaration -pthread
LDFLAGS :=
SRC     := $(wildcard t*.c)
BIN     := $(SRC:.c=)

all: $(BIN)

%: %.c
	$(CC) $(CFLAGS) $< $(LDFLAGS) -o $@

clean:
	rm -f $(BIN)
.PHONY: all clean