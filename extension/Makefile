CC      ?= gcc
CFLAGS  ?= -std=c17 -g \
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE \
	-Wall -Werror -pedantic

LDFLAGS_GPIO = -lcurl -lm -pthread
LDFLAGS_TUI  = -lncurses -lpanel

.PHONY: all clean

all: GPIO_Reader TUI

GPIO_Reader: GPIO_Reader.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS_GPIO)

TUI: TUI.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS_TUI)

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f *.o GPIO_Reader TUI
