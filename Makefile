# Compiler
CXX = g++
CC = gcc

# Compiler flags
CFLAGS = -Wall -g -I include/glad/include -I include
CXXFLAGS = -Wall -g -I include/glad/include -I include

#Linker flags
LIBS = -lglfw -lGL -ldl

# Target executable
TARGET = main

# For deleting the target
TARGET_DEL = main

# Source files
SRCS = src/main.cpp include/glad/src/glad.c src/incstb.cpp

OBJS = main.o glad.o incstb.o


# Default rule to build and run the executable
all: $(TARGET)
	cp $(TARGET) build

# Object files
glad.o: include/glad/src/glad.c
	$(CC) $(CFLAGS) -c include/glad/src/glad.c -o glad.o

incstb.o: src/incstb.cpp
	$(CXX) $(CXXFLAGS) -c src/incstb.cpp -o incstb.o

# Rule to link object files into the target executable
$(TARGET): $(OBJS)
	$(CXX) -o $(TARGET) $(OBJS) $(CXXFLAGS) $(LIBS)

# Rule to compile .cpp files into .o files
%.o: %.cpp %.c
	$(CXX) -c $< -o $@ $(CXXFLAGS)

main.o: src/main.cpp
	$(CXX) -c $< -o $@ $(CXXFLAGS)


# Rule to run the executable
run: $(TARGET)
	$(TARGET)

# Clean rule to remove generated files
clean:
	rm $(TARGET_DEL) $(OBJS)
