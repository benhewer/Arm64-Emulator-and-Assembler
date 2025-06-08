CC      ?= gcc
CFLAGS  ?= -std=c17 -g \
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE \
	-Wall -Werror -pedantic \
	-Isrc -Iinclude

SRC_DIR      := src
INSTRS_DIR   := $(SRC_DIR)/instructions
PARSE_DIR    := $(SRC_DIR)/parse

SRC_INSTRS   := $(wildcard $(INSTRS_DIR)/*.c)
SRC_PARSE    := $(wildcard $(PARSE_DIR)/*.c)

SRC_COMMON   := \
	parse.c parse_map.c instruction_groups.c \
	mnemonic_tree.c token.c tokeniser.c map.c linked_list.c utilities.c

OBJS_COMMON  := $(patsubst %.c, %.o, $(addprefix $(SRC_DIR)/, $(SRC_COMMON)))
OBJS_INSTRS  := $(patsubst %.c, %.o, $(SRC_INSTRS))
OBJS_PARSE   := $(patsubst %.c, %.o, $(SRC_PARSE))

ASSEMBLE_OBJS := $(SRC_DIR)/assemble.o $(OBJS_COMMON) $(OBJS_INSTRS) $(OBJS_PARSE)
EMULATE_OBJS  := $(SRC_DIR)/emulate.o $(SRC_DIR)/instruction_groups.o $(SRC_DIR)/utilities.o $(OBJS_INSTRS)

.PHONY: all clean assemble emulate

all: assemble emulate

assemble: $(ASSEMBLE_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

emulate: $(EMULATE_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	$(RM) -f $(SRC_DIR)/*.o $(INSTRS_DIR)/*.o $(PARSE_DIR)/*.o assemble emulate

