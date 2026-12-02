CC = gcc
CFLAGS = -O2

all: teste_equivalencia experimento

teste_equivalencia: teste_equivalencia.c versoes.h
	$(CC) $(CFLAGS) -o $@ teste_equivalencia.c

experimento: experimento.c versoes.h contador.h
	$(CC) $(CFLAGS) -o $@ experimento.c

teste: teste_equivalencia
	./teste_equivalencia

rodar: experimento
	./experimento

clean:
	rm -f teste_equivalencia experimento

.PHONY: all teste rodar clean
