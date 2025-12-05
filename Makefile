# ===============================
# Makefile for zsh-get-man
# ===============================

CC = gcc
CFLAGS = -O2 -Wall
SRC = src/zsh_man.c
OUT = bin/zsh_man

all: $(OUT)

$(OUT): $(SRC)
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
