CFLAGS=-std=c99 -Wall -pedantic -g
BIN=ipkcpc
LDFLAGS = -lm
CC=gcc
RM=rm -f
FILES= ipkcpc.o error.o

ALL: $(FILES) 
	$(CC) $(CFLAGS) -o $(BIN) $(FILES) $(LDFLAGS) 

clean:
	$(RM) *.o $(BIN)