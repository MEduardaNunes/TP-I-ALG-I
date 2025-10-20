# Compilador e flags
CC = g++
CXFLAGS = -Wall -Wextra -Wpedantic -Wconversion -Wformat-security -Werror
CXDEBUG = -g
CXVER = -std=c++17

# Diretórios e arquivos
SRC = src/*.cpp
INCLUDE = include/
EXEC = tp1.out

# Arquivos objetos
Esfera.o: ./include/Esfera.hpp ./src/Esfera.cpp
	g++ -c ./src/Esfera.cpp -o Esfera.o

Grafo.o: ./include/Grafo.hpp ./include/Esfera.hpp ./src/Grafo.cpp
	g++ -c ./src/Grafo.cpp -o Grafo.o

Local.o: ./include/Local.hpp ./include/Grafo.hpp ./include/Pessoa.hpp ./src/Local.cpp
	g++ -c ./src/Local.cpp -o Local.o

Pessoa.o: ./include/Pessoa.hpp ./include/Grafo.hpp ./src/Pessoa.cpp
	g++ -c ./src/Pessoa.cpp -o Pessoa.o

# Regra padrão
all: compile

# Compilação normal
compile: Esfera.o Grafo.o Local.o Pessoa.o 
	$(CC) $(CXFLAGS) $(CXVER) -I$(INCLUDE) $(SRC) -o $(EXEC)

# Compilação em modo de depuração
debug: Esfera.o Grafo.o Local.o Pessoa.o 
	$(CC) $(CXFLAGS) $(CXVER) $(CXDEBUG) -I$(INCLUDE) $(SRC) -o $(EXEC)

# Limpeza de arquivos compilados
clean:
	rm -f $(EXEC) ./*.o

.PHONY: all clean debug compile

# Testes
run: compile
	./$(EXEC) < ./entradas/entrada10.txt

# Tempo
time: compile 
	time ./$(EXEC) < ./entradas/entrada10.txt

teste: compile
	valgrind --leak-check=full ./$(EXEC) < ./entradas/entrada10.txt