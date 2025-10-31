CC=g++

CFLAGS=-c -Wall
objects= lab9.o
target= matrix

target: $(objects)
	$(CC) $(objects) -o $(target)

%.o: %.cpp
	$(CC) $(CFLAGS) $<

clean:
	rm -rf *.o $(target)