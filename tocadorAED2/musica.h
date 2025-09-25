#ifndef MUSICA_H
#define MUSICA_H

#include <stdio.h> // Necessário para FILE* no getter de exportação

typedef struct musica t_musica;

t_musica* musica_criar();

// Callbacks para a lista genérica
void musica_imprimir(void* p);
int musica_cmp_nome(void* carga, void* chave);
void musica_destruir(void* p);

// Funções "getter" para garantir o encapsulamento
const char* musica_get_nome(t_musica* m);
const char* musica_get_cantor(t_musica* m);
int musica_get_ano(t_musica* m);
int musica_get_duracao(t_musica* m);

// Função para exportar os dados de uma música para um arquivo
void musica_exportar(t_musica* m, FILE* f);


#endif // MUSICA_H