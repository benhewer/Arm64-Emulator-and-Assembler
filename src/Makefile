CC      ?= gcc
CFLAGS  ?= -std=c17 -g\
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE\
	-Wall -Werror -pedantic

INSTRS_DIR := instructions

.SUFFIXES: .c .o

.PHONY: all clean

all: assemble emulate

assemble: assemble.o 
emulate: emulate.o fde_cycle.o utilities.o instruction_groups.o $(patsubst %.c,%.o,$(wildcard $(INSTRS_DIR)/*.c))
tokeniser: tokeniser.o mnemonics.o token.o map.o

clean:
	$(RM) *.o instructions/*.o assemble emulate
	
