#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"
#include "musica.h"

// Função para ler linha
static void ler_linha(char* buf, size_t n) {
    if (fgets(buf, (int)n, stdin)) {
        size_t len = strlen(buf);
        if (len && buf[len - 1] == '\n')
            buf[len - 1] = 0;
    }
}

int main() {
    t_player* pl = player_criar();
    if (!pl) {
        puts("Falha ao criar player.");
        return 1;
    }

    int opt = -1;
    char nome[64];
    t_musica* musica;

    puts("=== Tocador de Musica ===");
    puts("0. Sair");
    puts("1. Adicionar musica na biblioteca");
    puts("2. Buscar musica na biblioteca");
    puts("3. Remover musica da biblioteca");
    puts("4. Inserir musica da biblioteca na playlist");
    puts("5. Remover musica da playlist");
    puts("6. Tocar playlist");
    puts("7. Tocar musica individual");
    puts("8. Tocar ultimas K musicas");
    puts("9. Exportar biblioteca");

    while (opt != 0) {
        printf("\nOpcao: ");
        if (scanf("%d%*c", &opt) != 1)
            break;

        switch (opt) {
        case 0:
            puts("Fechando player...");
            break;
        case 1:
            musica = musica_criar();
            if (musica) {
                player_add_biblioteca(pl, musica);
                puts("Musica adicionada à biblioteca!");
            } else {
                puts("Falha ao criar musica.");
            }
            break;
        case 2:
            printf("Nome para buscar: ");
            ler_linha(nome, 64);
            musica = player_buscar_biblioteca_por_nome(pl, nome);
            if (musica) {
                printf("Musica encontrada: ");
                musica_imprimir(musica);
            } else {
                printf("Musica '%s' nao encontrada.\n", nome);
            }
            break;
        case 3:
            printf("Nome da musica para remover: ");
            ler_linha(nome, 64);
            musica = player_remover_biblioteca_por_nome(pl, nome);
            if (musica) {
                const char* nome_musica = musica_get_nome((t_musica*)musica);
                printf("Musica '%s' removida da biblioteca!\n", nome_musica);
                musica_destruir(musica);
            } else {
                printf("Musica '%s' nao encontrada na biblioteca.\n", nome);
            }
            break;
        case 4:
            printf("Nome da musica para inserir na playlist: ");
            ler_linha(nome, 64);
            musica = player_buscar_biblioteca_por_nome(pl, nome);
            if (musica) {
                player_add_playlist(pl, musica);
                puts("Musica inserida na playlist!");
            } else {
                printf("Musica '%s' nao encontrada na biblioteca.\n", nome);
            }
            break;
        case 5:
            printf("Nome da musica para remover da playlist: ");
            ler_linha(nome, 64);
            if (player_remover_playlist_por_nome(pl, nome)) {
                puts("Musica removida da playlist!");
            } else {
                puts("Musica nao encontrada na playlist.");
            }
            break;
        case 6:
            player_tocar_playlist(pl);
            break;
        case 7:
            printf("Nome da musica para tocar: ");
            ler_linha(nome, 64);
            player_tocar_musica(pl, nome);
            break;
        case 8:
            {
                int k;
                printf("Quantidade: ");
                scanf("%d%*c", &k);
                player_tocar_ultimas_k_musicas(pl, k);
            }
            break;
        case 9:
            player_exportar_biblioteca(pl);
            break;
        default:
            puts("Opcao invalida.");
        }
    }

    player_destruir(pl);
    return 0;
}