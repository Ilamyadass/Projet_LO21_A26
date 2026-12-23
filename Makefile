CC = gcc
CFLAGS = -Wall -Wextra -g
LDLIBS = -lm
SOURCES = main.c individu.c population.c
HEADERS = individu.h population.h

.PHONY: all f1 f2 run clean
all: f1

f1: ga_f1
f2: ga_f2

ga_f1: $(SOURCES) $(HEADERS) Makefile
	$(CC) $(CFLAGS) $(SOURCES) -o $@ $(LDLIBS)

ga_f2: $(SOURCES) $(HEADERS) Makefile
	$(CC) $(CFLAGS) -DF2 $(SOURCES) -o $@ $(LDLIBS)

run: ga_f1
	./ga_f1

clean:
	rm -f ga_f1 ga_f2
