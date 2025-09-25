
#include <stdlib.h>
#include <stdio.h>
#include "playlist.h"
#include "listase.h"
#include "musica.h"

struct playlist {
    t_lse* fila;
};

t_playlist* playlist_criar() {
    t_playlist* pl = (t_playlist*) malloc(sizeof(t_playlist));
    if (!pl) return NULL;
    pl->fila = lse_criar();
    return pl;
}

void playlist_destruir(t_playlist* pl) {
    if (!pl) return;
    // A playlist não é dona das músicas, então o callback de destruição é NULL
    lse_destruir(pl->fila, NULL);
    free(pl);
}

void playlist_inserir_final(t_playlist* pl, void* m) {
    if (pl && m) {
        lse_inserir_final(pl->fila, m);
    }
}

void* playlist_remover_inicio(t_playlist* pl) {
    if (!pl) return NULL;
    return lse_remover_inicio(pl->fila);
}

void* playlist_buscar_por_nome(t_playlist* pl, const char* nome) {
    if (!pl || !nome) return NULL;
    return lse_buscar(pl->fila, (void*)nome, musica_cmp_nome);
}

void* playlist_remover_por_nome(t_playlist* pl, const char* nome) {
    if (!pl || !nome) return NULL;
    return lse_remover_por_nome(pl->fila, (void*)nome, musica_cmp_nome);
}

void playlist_tocar(t_playlist* pl) {
    if (!pl) return;
    printf("Tocando playlist...\n");
    lse_imprimir(pl->fila, musica_imprimir);
}

int playlist_tamanho(t_playlist* pl) {
    if (!pl) return 0;
    return lse_tamanho(pl->fila);
}