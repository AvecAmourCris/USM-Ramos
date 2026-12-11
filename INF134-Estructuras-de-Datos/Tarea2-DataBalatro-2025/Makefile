
CXX = g++

SRC_DIR = main/ArchivosAux

CXXFLAGS = -Wall -Wextra -std=c++11 -g -I$(SRC_DIR)


SRCS_NAMES = main.cpp Juego.cpp ListaEnlazada.cpp ArbolBinario.cpp


OBJS = $(SRCS_NAMES:.cpp=.o)


TARGET = balatro


all: $(TARGET)


$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)


clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean run
