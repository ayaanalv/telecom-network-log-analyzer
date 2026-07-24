CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

# Override this when building, e.g.:
#   make STUDENT_ID=1234567
STUDENT_ID ?= student_id
TARGET = telecom_analyzer_1374078

OBJS = main.o log_io.o analytics.o billing.o search.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

main.o: main.c telecom.h
	$(CC) $(CFLAGS) -c main.c

log_io.o: log_io.c telecom.h
	$(CC) $(CFLAGS) -c log_io.c

analytics.o: analytics.c telecom.h
	$(CC) $(CFLAGS) -c analytics.c

billing.o: billing.c telecom.h
	$(CC) $(CFLAGS) -c billing.c

search.o: search.c telecom.h
	$(CC) $(CFLAGS) -c search.c

clean:
	rm -f *.o $(TARGET) success.csv dropped.csv

.PHONY: all clean
