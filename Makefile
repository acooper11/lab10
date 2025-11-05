CXX = g++
CXXFLAGS = -Wall -std=c++17

all: calc

calc: main.o calculator.o
	$(CXX) $(CXXFLAGS) -o calc main.o calculator.o

main.o: main.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c main.cpp

calculator.o: calculator.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c calculator.cpp

clean:
	rm -f *.o calc