CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11
GTK_CFLAGS := $(shell pkg-config --cflags gtk4)
GTK_LIBS := $(shell pkg-config --libs gtk4)

file-viewer: src/main.c
	$(CC) $(CFLAGS) $(GTK_CFLAGS) $< -o $@ $(GTK_LIBS)
