CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O3 -march=native
TARGET = agm
SOURCE = main.cpp

all: $(TARGET)

$(TARGET): $(SOURCE) Graph.hpp Algorithms.hpp IO.hpp
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET) *.o resultados.csv *.png

plot:
	python3 plot_metrics.py
