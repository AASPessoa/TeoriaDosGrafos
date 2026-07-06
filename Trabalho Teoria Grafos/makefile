CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Iinclude

SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)

TARGET = gmst

all: $(TARGET)

$(TARGET): $(OBJ) main.o
	$(CXX) $(CXXFLAGS) $^ -o $(TARGET)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o *.o $(TARGET)