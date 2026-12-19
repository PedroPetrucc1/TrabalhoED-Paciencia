CC = gcc
CFLAGS = -Wall -Wextra -g -Isrc

HEADERS = src/cartas.h src/pilha.h src/lista.h src/jogo.h

all: paciencia

paciencia: src/main.o src/cartas.o src/pilha.o src/lista.o src/jogo.o
	$(CC) $(CFLAGS) -o $@ $^

teste_pilha: testes/teste_pilha.o src/cartas.o src/pilha.o
	$(CC) $(CFLAGS) -o $@ $^

teste_lista: testes/teste_lista.o src/cartas.o src/lista.o
	$(CC) $(CFLAGS) -o $@ $^

teste_jogo: testes/teste_jogo.o src/cartas.o src/pilha.o src/lista.o src/jogo.o
	$(CC) $(CFLAGS) -o $@ $^

test: teste_pilha teste_lista teste_jogo
	./teste_pilha
	./teste_lista
	./teste_jogo

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o testes/*.o paciencia teste_pilha teste_lista teste_jogo

.PHONY: all test clean