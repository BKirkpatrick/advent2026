# Which program to build: src/$(PROG).cpp -> build/$(PROG)
# Override on the command line, e.g.  make run PROG=day1
PROG ?= main

CXX      := clang++
CXXFLAGS := -std=c++20 -Wall -Wextra -g

SRC := src/$(PROG).cpp
BIN := build/$(PROG)

.PHONY: compile run clean

compile: $(BIN)

# Only recompiles when the .cpp file has changed
$(BIN): $(SRC)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -o $@ $<

run: $(BIN)
	./$(BIN)

clean:
	rm -rf build
