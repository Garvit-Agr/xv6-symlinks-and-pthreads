CC=gcc
CFLAGS=-Wall -Wextra -g -pthread
TARGET=airport-troubles

SRCS=$(wildcard *.c)
OBJS=$(SRCS:.c=.o)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $<

-include $(OBJS:.o=.d)

clean:
	rm -f $(TARGET) $(OBJS) $(OBJS:.o=.d)
	rm -rf $(TARGET).dSYM

.PHONY: clean
