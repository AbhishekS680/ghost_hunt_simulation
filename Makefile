CC = gcc
CFLAGS = -Wall -Wextra -g -pthread

hunt: main.o house.o hunter.o ghost.o helpers.o utils.o
		$(CC) $(CFLAGS) -o hunt main.o house.o hunter.o ghost.o helpers.o utils.o

main.o: main.c defs.h house.h hunter.h ghost.h helpers.h
		$(CC) $(CFLAGS) -c main.c

house.o: house.c house.h defs.h helpers.h utils.h
		$(CC) $(CFLAGS) -c house.c

hunter.o: hunter.c hunter.h defs.h helpers.h utils.h
		$(CC) $(CFLAGS) -c hunter.c

ghost.o: ghost.c ghost.h defs.h helpers.h utils.h
		$(CC) $(CFLAGS) -c ghost.c

helpers.o: helpers.c helpers.h defs.h
		$(CC) $(CFLAGS) -c helpers.c

utils.o: utils.c utils.h defs.h helpers.h
		$(CC) $(CFLAGS) -c utils.c

# Removes the old executable and the old logs
clean:
		rm -f hunt *.o log_*.csv