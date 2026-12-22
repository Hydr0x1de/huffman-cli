CC = g++
CXXFLAGS = -std=c++20 -Iinclude
SRC = $(wildcard src/*.cpp)
TARGET = dist/hfm

CFORMAT ?= clang-format
SOURCES = $(wildcard src/*.cpp)
INCLUDE = include

.PHONY: run clean format format-check

$(TARGET): $(SRC)
	$(CC) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

format:
	$(CFORMAT) -i $(SOURCES)

format-check:
	$(CFORMAT) --dry-run --Werror $(SOURCES)

clean:
	rm -rf build/* dist/*
