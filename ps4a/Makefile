# Compiler and flags
CC       = g++
CFLAGS   = -std=c++17 -Wall -Werror -pedantic -g
LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-system

# Executables and library
MAIN_EXE   = Sokoban
STATICLIB  = Sokoban.a

# Source files
LIB_SRCS   = Sokoban.cpp
LIB_OBJS   = $(LIB_SRCS:.cpp=.o)

MAIN_SRCS  = main.cpp
MAIN_OBJS  = $(MAIN_SRCS:.cpp=.o)

# Test level file for valgrind
TEST_LEVEL = sokoban/level1.lvl

.PHONY: all clean lint valgrind

# Default target
all: $(MAIN_EXE) $(STATICLIB)

# Static library
$(STATICLIB): $(LIB_OBJS)
	ar rcs $@ $(LIB_OBJS)

# Main executable
$(MAIN_EXE): $(MAIN_OBJS) $(STATICLIB)
	$(CC) $(CFLAGS) -o $@ $(MAIN_OBJS) $(STATICLIB) $(LDFLAGS)

# Compile object files
Sokoban.o: Sokoban.cpp Sokoban.hpp
	$(CC) $(CFLAGS) -c Sokoban.cpp -o Sokoban.o

main.o: main.cpp Sokoban.hpp
	$(CC) $(CFLAGS) -c main.cpp -o main.o

# Valgrind run
valgrind: $(MAIN_EXE)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(MAIN_EXE) $(TEST_LEVEL)

# Clean up
clean:
	rm -f *.o $(MAIN_EXE) $(STATICLIB)

# Lint check
lint:
	cpplint *.cpp *.hpp
