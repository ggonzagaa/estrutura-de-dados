#Compilador
CXX = g++
CXXFLAGS = -Wall -g -Iinclude

all: pastas bin/tp1.out

pastas:
	mkdir -p bin obj


bin/tp1.out: obj/main.o obj/cliente.o obj/acao.o obj/sistema.o
	$(CXX) $(CXXFLAGS) obj/main.o obj/cliente.o obj/acao.o obj/sistema.o -o bin/tp1.out


#Objetos
obj/main.o: src/main.cpp
	$(CXX) $(CXXFLAGS) -c src/main.cpp -o obj/main.o

obj/cliente.o: src/cliente.cpp
	$(CXX) $(CXXFLAGS) -c src/cliente.cpp -o obj/cliente.o

obj/acao.o: src/acao.cpp
	$(CXX) $(CXXFLAGS) -c src/acao.cpp -o obj/acao.o

obj/sistema.o: src/sistema.cpp
	$(CXX) $(CXXFLAGS) -c src/sistema.cpp -o obj/sistema.o


clean:
	rm -f obj/*.o
	rm -f bin/tp1.out

run: all
	./bin/tp1.out