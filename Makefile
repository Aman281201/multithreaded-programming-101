CC      := gcc
CFLAGS  := -Wall -O2
LDLIBS  := -lpthread

BINS := deadlock-avoidance counting-semaphore hybrid-synchronization

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

clean:
	rm -f $(BINS)

.PHONY: all clean
