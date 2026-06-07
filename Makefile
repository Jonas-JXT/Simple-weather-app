CC = gcc # Flag for implicit rules

CFLAGS  = -Wall -Wextra -O2 -I/c/msys64/mingw64/include -Ilib
LDFLAGS = -lcurl

SRCS := $(wildcard src/*.c) lib/cJSON.c
OBJS := $(SRCS:.c=.o)

.PHONY: all clean

all: weather

weather: $(OBJS)
	$(CC) $(CFLAGS) -o weather $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /f /q src\*.o lib\*.o weather.exe