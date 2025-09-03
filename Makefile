aCCC = gcc
CFLAGS = -Wall -Wextra

all : game2048

game2048 : game2048.o utility.o
	$(CC) -o $@ $(CFLAGS) $^

game2048.o : game2048.c utility.h
	$(CC) -c $(CFLAGS) $^ 

utility.o : utility.c utility.h
	$(CC) -c $(CFLAGS) $^

clean:
	rm game2048 *.o *.gch