#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "musica.h"

struct musica {
    char nome[60];
    char genero[30];
    int duracao;
    char album[60];
    char cantor[60];
    int ano;
};

static void ler_linha_musica(char* buf, size_t n) {
    if (fgets(buf, (int)n, stdin)) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[len - 1] = '\0';
    }
}

t_musica* musica_criar() {
    t_musica* m = (t_musica*) malloc(sizeof(t_musica));
    if (!m) return NULL;

    printf("Nome: ");
    ler_linha_musica(m->nome, 60);
    printf("Genero: ");
    ler_linha_musica(m->genero, 30);
    printf("Duracao: ");
    scanf("%d", &m->duracao);
    getchar(); // Consome o '\n'
    printf("Album: ");
    ler_linha_musica(m->album, 60);
    printf("Cantor: ");
    ler_linha_musica(m->cantor, 60);
    printf("Ano: ");
    scanf("%d", &m->ano);
    getchar(); // Consome o '\n'

    return m;
}


void musica_imprimir(void* p) {
    if (!p) return;
    t_musica* m = (t_musica*)p;
    printf("%s (%s, %d) [%ds]\n", m->nome, m->cantor, m->ano, m->duracao);
}

int musica_cmp_nome(void* carga, void* chave) {
    t_musica* m = (t_musica*)carga;
    char* nome_chave = (char*)chave;
    return strcmp(m->nome, nome_chave);
}

void musica_destruir(void* p) {
    if (p) {
        free(p);
    }
}

// Implementação dos getters
const char* musica_get_nome(t_musica* m) {
    return m ? m->nome : NULL;
}

const char* musica_get_cantor(t_musica* m) {
    return m ? m->cantor : NULL;
}

int musica_get_ano(t_musica* m) {
    return m ? m->ano : -1;
}

int musica_get_duracao(t_musica* m) {
    return m ? m->duracao : -1;
}

// Implementação da função de exportar para arquivo
void musica_exportar(t_musica* m, FILE* f) {
    if (!m || !f) return;
    fprintf(f, "Nome: %s\n", m->nome);
    fprintf(f, "Genero: %s\n", m->genero);
    fprintf(f, "Duracao: %d\n", m->duracao);
    fprintf(f, "Album: %s\n", m->album);
    fprintf(f, "Cantor: %s\n", m->cantor);
    fprintf(f, "Ano: %d\n", m->ano);
    fprintf(f, "--------------------\n");
}