CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -Wno-deprecated-declarations
GTK_CFLAGS := $(patsubst -I%, -isystem%, $(shell pkg-config --cflags gtk4))
GTK_LIBS := $(shell pkg-config --libs gtk4)

file-viewer: src/main.c
	$(CC) $(CFLAGS) $(GTK_CFLAGS) $< -o $@ $(GTK_LIBS)
