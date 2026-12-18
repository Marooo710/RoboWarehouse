CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic

TARGET   := robowarehouse
SRCS     := main.cpp DataStructures.cpp Warehouse.cpp InputUtils.cpp
HEADERS  := DataStructures.h Warehouse.h InputUtils.h

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) tests/test_robowarehouse
