CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17

all:
	$(CXX) $(CXXFLAGS) main.cpp Conta.cpp -o caixa

run: all
	./caixa

clean:
	rm -f caixa caixa.exe

.PHONY: all run clean
