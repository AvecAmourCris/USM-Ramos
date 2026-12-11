
OS := $(shell uname -s)

ifeq ($(OS),Darwin)

	CXX = clang++
	CXXFLAGS = -Wall -Wextra -std=c++11
else

	CXX = g++
	CXXFLAGS = -Wall -Wextra -std=c++11
endif

TARGET = programa

all: $(TARGET)

$(TARGET): main.cpp tda.h
	$(CXX) $(CXXFLAGS) main.cpp -o $(TARGET)

clean:
	rm -f $(TARGET)