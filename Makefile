CXX = g++

CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

SRC = src/main.cpp \
      src/process.cpp \
      src/cpu.cpp \
      src/memory.cpp \
      src/manager.cpp

TARGET = taskmanager

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
