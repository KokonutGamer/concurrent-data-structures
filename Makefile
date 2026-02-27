# Variables
CC = gcc
CFLAGS = -Wall -pthread
SOURCES = driver.c spin_lock.c tas.s atomic_counter.c cas.s
TARGET = concurrent_count

# The default rule that runs when you just type 'make'
all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

# A rule to clean up the executable
clean:
	rm -f $(TARGET)