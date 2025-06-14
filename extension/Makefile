CC      ?= gcc
CFLAGS  ?= -std=c17 -g \
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE \
	-Wall -Werror -pedantic \

LDFLAGS = -lcurl -lm

SRC      := curling.c read_gps.c
OBJS  := $(patsubst %.c, %.o, $(SRC))

.PHONY: all clean

all: curling

curling: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(OBJS) curling