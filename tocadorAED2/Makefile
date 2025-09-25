CC=gcc
CFLAGS=-Wall -g
EXEC=tocador
OBJS=main.o listase.o musica.o playlist.o player.o

# Regra principal: criar o executável
all: $(EXEC)

# Regra de ligação: junta os arquivos objeto para criar o executável
$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJS)

# Regras de compilação: transforma cada .c em um .o
main.o: main.c player.h musica.h
	$(CC) $(CFLAGS) -c main.c

player.o: player.c player.h playlist.h listase.h musica.h
	$(CC) $(CFLAGS) -c player.c

playlist.o: playlist.c playlist.h listase.h musica.h
	$(CC) $(CFLAGS) -c playlist.c

musica.o: musica.c musica.h
	$(CC) $(CFLAGS) -c musica.c

listase.o: listase.c listase.h
	$(CC) $(CFLAGS) -c listase.c

# Regra para limpar os arquivos gerados
clean:
	rm -f $(OBJS) $(EXEC) musicas.txt

# Regra para executar o programa
run: $(EXEC)
	./$(EXEC)