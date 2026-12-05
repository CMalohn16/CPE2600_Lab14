CC=gcc
CFLAGS=-c -Wall -g
SOURCES= bankClient.c bankServer.c bankActions.c
OBJECTS=$(SOURCES:.c=.o)
EXECUTABLES=server client

all: $(SOURCES) $(EXECUTABLES)

# pull in dependency info for *existing* .o files
-include $(OBJECTS:.o=.d)

server: bankActions.o bankServer.o
	$(CC) bankActions.o bankServer.o $(LDFLAGS) -o $@

client: bankClient.o
	$(CC) bankClient.o $(LDFLAGS) -o $@

.c.o: 
	$(CC) $(CFLAGS) $< -o $@
	$(CC) -MM $< > $*.d

clean:
	rm -rf $(OBJECTS) $(EXECUTABLES) *.d



