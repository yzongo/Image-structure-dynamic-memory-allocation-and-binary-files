CC=gcc
CFLAGS= -Wall -Wextra -MMD -g

OBJ = image-proba.o image.o main.o test.o

main :  $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o  main


%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f *.o *.d main

include $(wildcard .d)