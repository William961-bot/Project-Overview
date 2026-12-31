CC = g++
CCFLAGS = -Wall -Werror -pedantic -std=c++11
LDFLAGS =

# Source files and targets
SRC = ps7.cpp
TARGET = ps7

# Object files
OBJ = $(SRC:.cpp=.o)

# Input and output files
LOG_FILES = $(wildcard logs/device*_intouch.log)
RPT_FILES = $(LOG_FILES:logs/%=logs/%.rpt)

# Default target
all: $(TARGET)

# Build the main program
$(TARGET): $(OBJ)
	$(CC) $(CCFLAGS) $(LDFLAGS) -o $@ $^

# Pattern rule for object files
%.o: %.cpp
	$(CC) $(CCFLAGS) -c $< -o $@

# Process all log files to generate reports
reports: logs/device1_intouch.log.rpt logs/device2_intouch.log.rpt logs/device3_intouch.log.rpt logs/device4_intouch.log.rpt logs/device5_intouch.log.rpt logs/device6_intouch.log.rpt

# Copy reports to project directory
copy-reports: reports
	cp logs/*.rpt .

# Rule to generate report files
logs/%.rpt: logs/% $(TARGET)
	./$(TARGET) logs/$*

# Generate report files individually
logs/device1_intouch.log.rpt: logs/device1_intouch.log $(TARGET)
	./$(TARGET) logs/device1_intouch.log

logs/device2_intouch.log.rpt: logs/device2_intouch.log $(TARGET)
	./$(TARGET) logs/device2_intouch.log

logs/device3_intouch.log.rpt: logs/device3_intouch.log $(TARGET)
	./$(TARGET) logs/device3_intouch.log

logs/device4_intouch.log.rpt: logs/device4_intouch.log $(TARGET)
	./$(TARGET) logs/device4_intouch.log

logs/device5_intouch.log.rpt: logs/device5_intouch.log $(TARGET)
	./$(TARGET) logs/device5_intouch.log

logs/device6_intouch.log.rpt: logs/device6_intouch.log $(TARGET)
	timeout 30s ./$(TARGET) logs/device6_intouch.log

# Valgrind memory check target with timeout
valgrind: $(TARGET)
	timeout 30s valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) logs/device1_intouch.log

# Clean target - remove object files, executable, and report files
clean:
	rm -f $(OBJ) $(TARGET) logs/*.rpt *.rpt

.PHONY: all reports copy-reports valgrind lint clean
