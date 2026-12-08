CLIENT_SOURCES = client_main.c client.c network.c transfer.c
SERVER_SOURCES = server_main.c server.c network.c transfer.c

all: client server

client: $(CLIENT_SOURCES)
	gcc -o $@ $(CLIENT_SOURCES) -lncurses

server: $(SERVER_SOURCES)
	gcc -o $@ $(SERVER_SOURCES)

clean:
	rm -f client server

.PHONY: all clean
