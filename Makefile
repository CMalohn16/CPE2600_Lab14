CC=gcc
CFLAGS=-c -Wall -g
LDFLAGS=-ljpeg
SOURCES= bankClient.c bankServer.c
OBJECTS=$(SOURCES:.c=.o)
EXECUTABLES=server client

all: $(SOURCES) $(EXECUTABLES)

# pull in dependency info for *existing* .o files
-include $(OBJECTS:.o=.d)

server: bankServer.o
	$(CC) bankServer.o $(LDFLAGS) -o $@

client: bankClient.o
	$(CC) bankClient.o $(LDFLAGS) -o $@

.c.o: 
	$(CC) $(CFLAGS) $< -o $@
	$(CC) -MM $< > $*.d

clean:
	rm -rf $(OBJECTS) $(EXECUTABLES) *.d



