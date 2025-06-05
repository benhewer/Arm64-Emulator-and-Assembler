CC      ?= gcc
CFLAGS  ?= -std=c17 -g \
	-D_POSIX_SOURCE -D_DEFAULT_SOURCE \
	-Wall -Werror -pedantic \
	-Isrc -Iinclude

SRC_DIR := src
INSTRS_DIR := $(SRC_DIR)/instructions
PARSE_DIR := $(SRC_DIR)/parse

SRC_COMMON := \
	assemble.c emulate.c parse.c parse_map.c instruction_groups.c \
	mnemonic_tree.c token.c tokeniser.c map.c linked_list.c utilities.c

SRC_INSTRS := $(wildcard $(INSTRS_DIR)/*.c)
SRC_PARSE := $(wildcard $(PARSE_DIR)/*.c)

OBJS_COMMON := $(patsubst %.c, %.o, $(addprefix $(SRC_DIR)/, $(SRC_COMMON)))
OBJS_INSTRS := $(patsubst %.c, %.o, $(SRC_INSTRS))
OBJS_PARSE := $(patsubst %.c, %.o, $(SRC_PARSE))

.PHONY: all clean

all: assemble emulate

assemble: $(SRC_DIR)/emulate.o \
         $(SRC_DIR)/instruction_groups.o \
         $(SRC_DIR)/utilities.o \
         $(SRC_DIR)/linked_list.o \
         $(SRC_DIR)/map.o \
         $(SRC_DIR)/mnemonic_tree.o \
         $(SRC_DIR)/token.o \
         $(SRC_DIR)/tokeniser.o \
         $(SRC_INSTRS) \
         $(SRC_PARSE)
	$(CC) $(CFLAGS) -o $@ $^

emulate: $(SRC_DIR)/emulate.o \
         $(SRC_DIR)/instruction_groups.o \
         $(SRC_DIR)/utilities.o \
         $(SRC_INSTRS)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	$(RM) -f $(SRC_DIR)/*.o $(INSTRS_DIR)/*.o $(PARSE_DIR)/*.o assemble emulate
