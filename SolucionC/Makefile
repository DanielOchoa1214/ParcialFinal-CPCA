CC = gcc-13
CFLAGS = -fopenmp -g

SRCS := $(shell find . -name "*.c")

TARGET = SolucionC

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)