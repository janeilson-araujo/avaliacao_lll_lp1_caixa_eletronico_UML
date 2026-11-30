CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

FONTES   = main.cpp Conta.cpp
OBJETOS  = $(FONTES:.cpp=.o)

ifeq ($(OS),Windows_NT)
    EXECUTAVEL = caixa.exe
else
    EXECUTAVEL = caixa
endif

ifeq ($(shell echo $$0),$$0)
    APAGAR = del /Q /F
else
    APAGAR = rm -f
endif

all: $(EXECUTAVEL)

$(EXECUTAVEL): $(OBJETOS)
	$(CXX) $(CXXFLAGS) $(OBJETOS) -o $(EXECUTAVEL)

%.o: %.cpp Conta.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(EXECUTAVEL)
	./$(EXECUTAVEL)

clean:
	-$(APAGAR) $(OBJETOS) $(EXECUTAVEL)

.PHONY: all run clean
