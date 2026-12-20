# Runs the firmware on a PC. Needs gcc (Linux, macOS or WSL) and Python 3 with matplotlib for `simulate`.
CC ?= gcc
CFLAGS = -std=gnu11 -O2 -Wall -U_FORTIFY_SOURCE -Dmain=firmware_main -Dprintf=firmware_printf -Ifake_board -Ifake_board/a/b -I../ProjectFiles -fno-builtin
OUT ?= build

all: test

test: $(OUT)/unit
	$(OUT)/unit

$(OUT)/unit: test_greenhouse.c ../ProjectFiles/greenhouse.c ../ProjectFiles/greenhouse.h
	mkdir -p $(OUT)
	$(CC) -O2 -Wall -Wextra -o $@ test_greenhouse.c ../ProjectFiles/greenhouse.c

$(OUT)/firmware: ../ProjectFiles/main.c ../ProjectFiles/greenhouse.c fake_board/fake_board.c fake_board/main.h
	mkdir -p $(OUT)
	$(CC) $(CFLAGS) -c -o $(OUT)/main.o ../ProjectFiles/main.c
	$(CC) -O2 -Wall -Ifake_board -o $@ $(OUT)/main.o ../ProjectFiles/greenhouse.c fake_board/fake_board.c

firmware: $(OUT)/firmware

.PHONY: all test firmware
