CC      = gcc
CFLAGS  = -Wall -Wextra -g
LDFLAGS = -lm
EXEC    = ga
OBJ     = main.o individu.o population.o

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(LDFLAGS)

main.o: main.c individu.h population.h
	$(CC) $(CFLAGS) -c main.c

individu.o: individu.c individu.h
	$(CC) $(CFLAGS) -c individu.c

population.o: population.c population.h individu.h
	$(CC) $(CFLAGS) -c population.c

run: $(EXEC)
	./$(EXEC)

clean:
	rm -f $(OBJ) $(EXEC)