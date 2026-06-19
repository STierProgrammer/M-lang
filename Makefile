CC := gcc
SRC := $(shell find src -type f -name '*.c')

all:
	$(CC) -Iinclude $(SRC) -o mc

