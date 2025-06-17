CC      ?= gcc
CFLAGS  ?= -std=c17 -g \
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE \
	-Wall -Werror -pedantic \

LDFLAGS = -lcurl -lm -pthread

SRC      := GPIO_Reader.c
OBJS  := $(patsubst %.c, %.o, $(SRC))

.PHONY: all clean

all: GPIO_Reader

GPIO_Reader: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(OBJS) GPIO_Reader
