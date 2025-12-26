# Makefile for TPC-H Query 5 implementation
# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -O2
INCLUDES = -I include
LIBS = -pthread

# Directories
SRCDIR = src
INCDIR = include

# Source files
SOURCES = $(SRCDIR)/main.cpp $(SRCDIR)/query5.cpp

# Target executable
TARGET = tpch_query5.exe

# Default target
all: $(TARGET)

# Build target
$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) -o $(TARGET) $(LIBS)

# Clean build artifacts
clean:
	-rm -f tpch_query5.exe
	-rm -f *.txt

# Clean and rebuild
rebuild: clean all

# Show help
help:
	@echo "Available targets:"
	@echo "  all      - Build the project (default)"
	@echo "  clean    - Remove build artifacts"
	@echo "  rebuild  - Clean and build"
	@echo "  help     - Show this help message"

# Phony targets
.PHONY: all clean rebuild help