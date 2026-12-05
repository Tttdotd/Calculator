CC = gcc
CFLAGS = -Wall -Wextra -g $(shell pkg-config --cflags gtk4)
LDLIBS = $(shell pkg-config --libs gtk4)

BUILD_DIR = build
TARGET = $(BUILD_DIR)/calculator

SRCS = main.c window.c calculator.c
OBJS = $(SRCS:%.c=$(BUILD_DIR)/%.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDLIBS)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/main.o: window.h
$(BUILD_DIR)/window.o: window.h calculator.h
$(BUILD_DIR)/calculator.o: calculator.h

clean:
	rm -rf $(BUILD_DIR)
