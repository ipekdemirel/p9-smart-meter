CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g
DEPFLAGS = -MMD -MP
OBJS = main.o input.o analysis.o control.o report.o

smart_meter: $(OBJS)
	$(CC) $(CFLAGS) -o smart_meter $(OBJS)

%.o: %.c common.h
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $<

clean:
	rm -f *.o *.d smart_meter smart_meter.exe

.PHONY: clean

-include $(OBJS:.o=.d)
