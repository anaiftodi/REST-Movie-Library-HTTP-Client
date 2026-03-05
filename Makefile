CC=gcc
CFLAGS=-I.

client: client.c requests.c helpers.c buffer.c parson.c more_functions.c
	$(CC) -o client client.c requests.c helpers.c buffer.c parson.c more_functions.c -Wall

run: client
	./client

clean:
	rm -f *.o client
