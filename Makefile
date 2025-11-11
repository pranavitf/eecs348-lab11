# Compiler
CXX = g++

# Compiler flags
# -std=c++11 is used to ensure compatibility, as C++11 features are mentioned in the slides
# -Wall enables all common warnings
# -g adds debugging information
CXXFLAGS = -std=c++11 -Wall -g

# The target executable name
TARGET = matrix_ops

# The object files to be created
OBJS = main.o matrix.o

# Default rule: build the target executable
all: $(TARGET)

# Rule to link the target executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Rule to compile main.cpp into main.o
main.o: main.cpp matrix.h
	$(CXX) $(CXXFLAGS) -c main.cpp

# Rule to compile matrix.cpp into matrix.o
matrix.o: matrix.cpp matrix.h
	$(CXX) $(CXXFLAGS) -c matrix.cpp

# Rule to clean up object files and the executable
clean:
	rm -f $(TARGET) $(OBJS)