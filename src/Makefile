CC      ?= gcc
CFLAGS  ?= -std=c17 -g\
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE\
	-Wall -Werror -pedantic

INSTRS_DIR := instructions
PARSE_DIR := parse

.SUFFIXES: .c .o

.PHONY: all clean

all: assemble emulate parser test

assemble: assemble.o instruction_groups.o utilities.o mnemonic_tree.o token.o tokeniser.o map.o linked_list.o parse.o parse_map.o $(patsubst %.c,%.o,$(wildcard $(PARSE_DIR)/*.c))
parser: parser.o token.o utilities.o instruction_groups.o map.o linked_list.o $(patsubst %.c,%.o,$(wildcard $(INSTRS_DIR)/*.c)) $(patsubst %.c,%.o,$(wildcard $(PARSE_DIR)/*.c))
emulate: emulate.o fde_cycle.o utilities.o instruction_groups.o $(patsubst %.c,%.o,$(wildcard $(INSTRS_DIR)/*.c))
tokeniser: tokeniser.o mnemonics.o token.o map.o

clean:
	$(RM) *.o instructions/*.o parse/*.o assemble emulate parser test
	
