# Makefile for the CSE106 project (Swapnil Roy, ID 2026-2-60-475)
#   make        build ./cse106_test
#   make run    build and run all tests
#   make clean  remove the executable
CC     = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99

cse106_test: main.c numberTheory.c graphTheory.c numberTheory.h graphTheory.h
	$(CC) $(CFLAGS) main.c numberTheory.c graphTheory.c -o cse106_test

run: cse106_test
	./cse106_test

clean:
	rm -f cse106_test

.PHONY: run clean
