#include <stdio.h>
#include <stdlib.h>
#include "player.h"
#include "playlist.h"
#include "listase.h"
#include "musica.h"

struct player {
    t_lse* biblioteca;
    t_playlist* playlist;
    t_lse* historico;
};

// --- Funções e variáveis estáticas para os callbacks ---

// Para tocar as últimas K músicas
static int contador_k;
static int limite_k;

// Callback que imprime uma música e para após 'limite_k' execuções
void musica_imprimir_k_vezes_callback(void* p) {
    if (contador_k < limite_k) {
        musica_imprimir(p);
        contador_k++;
    }
}

// Para exportar a biblioteca
static FILE* arquivo_exportacao;

// Callback que chama a função de exportar de uma música
void musica_exportar_callback(void* p) {
    if (p && arquivo_exportacao) {
        musica_exportar((t_musica*)p, arquivo_exportacao);
    }
}

// --- Implementação do TAD Player ---

t_player* player_criar() {
    t_player* p = (t_player*) malloc(sizeof(t_player));
    if (!p) return NULL;
    p->biblioteca = lse_criar();
    p->playlist = playlist_criar();
    p->historico = lse_criar();
    return p;
}

void player_destruir(t_player* p) {
    if (!p) return;
    lse_destruir(p->biblioteca, musica_destruir);
    playlist_destruir(p->playlist);
    lse_destruir(p->historico, NULL);
    free(p);
}

void player_add_biblioteca(t_player* p, void* m) {
    if (p && m) {
        lse_inserir_final(p->biblioteca, m);
    }
}

void player_add_playlist(t_player* p, void* m) {
    if (p && m) {
        playlist_inserir_final(p->playlist, m);
    }
}

void* player_buscar_biblioteca_por_nome(t_player* p, const char* nome) {
    if (!p || !nome) return NULL;
    return lse_buscar(p->biblioteca, (void*)nome, musica_cmp_nome);
}

void* player_remover_biblioteca_por_nome(t_player* p, const char* nome) {
    if (!p || !nome) return NULL;
    playlist_remover_por_nome(p->playlist, nome);
    lse_remover_por_nome(p->historico, (void*)nome, musica_cmp_nome);
    return lse_remover_por_nome(p->biblioteca, (void*)nome, musica_cmp_nome);
}

void* player_remover_playlist_por_nome(t_player* p, const char* nome) {
    if (!p || !nome) return NULL;
    return playlist_remover_por_nome(p->playlist, nome);
}


void player_tocar_playlist(t_player* p) {
    if (!p || playlist_tamanho(p->playlist) == 0) {
        printf("Playlist vazia.\n");
        return;
    }

    printf("Tocando playlist...\n");

    t_lse* temp_list = lse_criar();
    void* musica;

    // Esvazia a playlist, tocando e guardando as músicas
    while ((musica = playlist_remover_inicio(p->playlist))) {
        musica_imprimir(musica);
        lse_inserir_inicio(p->historico, musica);
        lse_inserir_final(temp_list, musica);
    }

    // Restaura a playlist a partir da lista temporária
    while ((musica = lse_remover_inicio(temp_list))) {
        playlist_inserir_final(p->playlist, musica);
    }

    lse_destruir(temp_list, NULL);
}

void player_tocar_musica(t_player* p, const char* nome) {
    if (!p || !nome) return;
    void* musica = player_buscar_biblioteca_por_nome(p, nome);
    if (musica) {
        printf("Tocando: ");
        musica_imprimir(musica);
        lse_inserir_inicio(p->historico, musica);
    } else {
        printf("Musica '%s' nao encontrada na biblioteca.\n", nome);
    }
}

void player_tocar_ultimas_k_musicas(t_player* p, int k) {
    if (!p || k <= 0) return;

    int tam_historico = lse_tamanho(p->historico);
    if (tam_historico == 0) {
        printf("Historico vazio.\n");
        return;
    }
    if (k > tam_historico) {
        k = tam_historico;
    }
    printf("Tocando as ultimas %d musicas do historico...\n", k);

    // Configura as variáveis de controle do callback
    contador_k = 0;
    limite_k = k;
    lse_imprimir(p->historico, musica_imprimir_k_vezes_callback);
}

//Callback para exportar, sem acessar a estrutura interna da música.
void player_exportar_biblioteca(t_player* p) {
    if (!p || lse_tamanho(p->biblioteca) == 0) {
        puts("Biblioteca vazia. Nada para exportar.");
        return;
    }
    
    arquivo_exportacao = fopen("musicas.txt", "w");
    if (!arquivo_exportacao) {
        perror("Erro ao abrir musicas.txt");
        return;
    }

    // Usa lse_imprimir com o callback de exportação
    lse_imprimir(p->biblioteca, musica_exportar_callback);

    fclose(arquivo_exportacao);
    arquivo_exportacao = NULL; // Limpa a variável estática
    puts("Salvo em musicas.txt");
}