CC := gcc
CFLAGS := -Wall -Wextra -std=c11
SRC := $(wildcard *.c)
OBJ := $(patsubst %.c,%.o,$(SRC))

ifeq ($(OS),Windows_NT)
TARGET := addressbook.exe
RM_CMD := del /Q *.o $(TARGET) 2>nul
else
TARGET := addressbook
RM_CMD := rm -f *.o $(TARGET)
endif

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	$(RM_CMD)
