# Compiler and flags
CXX = g++
CC = gcc
CXXFLAGS = -Wall -g -O0
CFLAGS = -Wall -g -O0
SQLITE_SRC = sqlite/sqlite3.c
SQLITE_OBJ = sqlite3.o
SQLITE_INC = sqlite

# Target executable
TARGET = app

# Source files
SOURCES = app.cpp

# Default target
all: $(TARGET)

# Compile SQLite as C code
#$(SQLITE_OBJ): $(SQLITE_SRC)
#	$(CC) $(CFLAGS) -I$(SQLITE_INC) -c $(SQLITE_SRC) -o $(SQLITE_OBJ)

# Build the executable
$(TARGET): $(SOURCES) $(SQLITE_OBJ)
	$(CXX) $(CXXFLAGS) -I$(SQLITE_INC) $(SOURCES) $(SQLITE_OBJ) -o $(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts: add $(SQLITE_OBJ) to the list of files to remove
clean:
	rm -f $(TARGET) 

# Build and run
build-run: all run

.PHONY: all run clean build-run

# make		-- build the executable
# make run	-- run the program
# make clean  -- remove the executable
# make build-run -- build and run the program