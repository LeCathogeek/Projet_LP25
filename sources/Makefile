SOURCES = main.c client.c network.c server.c transfer.c
HEADERS = client.h network.h server.h transfer.h
OBJECTS = main.o client.o server.o network.o transfer.o

LP25: $(OBJECTS)
	gcc -o $@ $(OBJECTS)

%.o: %.c $(HEADERS)
	gcc -c $< -o $@

.PHONY: clean
clean:
	rm -f $(OBJECTS) $(TARGET)
