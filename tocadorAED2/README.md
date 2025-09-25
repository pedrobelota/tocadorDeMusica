Tocador de Música Simples em C


Este projeto implementa um tocador de músicas via linha de comando, utilizando estruturas de dados como listas simplesmente encadeadas para gerenciar uma biblioteca de músicas, uma playlist e um histórico de reprodução.

1. Como Compilar e Executar
O projeto é composto por múltiplos arquivos .c e .h e não depende de nenhuma biblioteca externa além da biblioteca padrão do C.

Compilação
Para compilar, utilize o GCC (GNU Compiler Collection), incluindo todos os arquivos de implementação (.c) na compilação.

"gcc main.c player.c playlist.c musica.c listase.c -o tocador"
Este comando irá gerar um arquivo executável chamado tocador.

Execução
Para executar o programa, simplesmente rode o arquivo compilado no seu terminal:

"./tocador"
Ao executar, um menu interativo será exibido, permitindo que você utilize todas as funcionalidades do programa.

2. Política de Memória Adotada
A estratégia de gerenciamento de memória é centralizada e projetada para evitar vazamentos de memória (memory leaks) e acessos indevidos (dangling pointers).

Quem é o "dono" das Músicas?
A biblioteca (contida dentro da estrutura t_player) é a única proprietária das instâncias de t_musica. Toda música criada dinamicamente (musica_criar) é adicionada à biblioteca.

Quem destrói as Músicas?
A responsabilidade pela destruição das músicas recai sobre a biblioteca. Isso acontece em dois cenários:

Remoção explícita: Quando o usuário remove uma música da biblioteca (opção 3 do menu), a função player_remover_biblioteca_por_nome a retira da lista e retorna seu ponteiro. A função main então chama musica_destruir para liberar a memória daquela instância específica.

Destruição do Player: Ao final do programa, quando player_destruir é chamada, ela invoca a função lse_destruir na lista da biblioteca, passando musica_destruir como um callback. Isso garante que todas as músicas remanescentes na biblioteca sejam devidamente liberadas.

E a Playlist e o Histórico?
A playlist e o histórico não são donos das músicas; eles apenas armazenam ponteiros para as instâncias de t_musica que existem na biblioteca. Por essa razão, ao destruir a playlist (playlist_destruir) ou o histórico, o callback de destruição de elementos é NULL, garantindo que eles não tentem liberar uma memória que não lhes pertence.

Essa política centraliza a responsabilidade, simplifica o gerenciamento e previne erros comuns como a dupla liberação de memória (double free).

3. Funcionalidades Implementadas
O programa oferece uma gama de funcionalidades para gerenciamento de músicas, organizadas em um menu simples:

1. Adicionar música na biblioteca: Cria uma nova música solicitando ao usuário os dados (nome, gênero, duração, álbum, cantor e ano) e a armazena na biblioteca.

2. Buscar música na biblioteca: Procura por uma música na biblioteca pelo seu nome exato e exibe seus detalhes se encontrada.

3. Remover música da biblioteca: Remove uma música da biblioteca pelo nome. Se a música também estiver na playlist ou no histórico, ela é removida dessas listas também.

4. Inserir música da biblioteca na playlist: Busca uma música na biblioteca e, se encontrada, a adiciona ao final da playlist.

5. Remover música da playlist: Remove uma música específica da playlist pelo nome, sem removê-la da biblioteca.

6. Tocar playlist: "Toca" (imprime no console) todas as músicas da playlist na ordem em que foram adicionadas. As músicas tocadas são adicionadas ao início do histórico de reprodução.

7. Tocar música individual: Busca uma música na biblioteca e a "toca" (imprime seus detalhes). A música tocada é adicionada ao histórico.

8. Tocar últimas K músicas: Exibe as últimas k músicas que foram tocadas, consultando o histórico de reprodução.

9. Exportar biblioteca: Salva os detalhes de todas as músicas da biblioteca em um arquivo de texto chamado musicas.txt.

4. Exemplos de Execução
A seguir, alguns exemplos de como interagir com o programa.

Exemplo 1: Adicionar e Buscar Músicas
=== Tocador de Musica ===
0. Sair
1. Adicionar musica na biblioteca
2. Buscar musica na biblioteca
3. Remover musica da biblioteca
4. Inserir musica da biblioteca na playlist
5. Remover musica da playlist
6. Tocar playlist
7. Tocar musica individual
8. Tocar ultimas K musicas
9. Exportar biblioteca

Opcao: 1
Nome: Bohemian Rhapsody
Genero: Rock
Duracao: 355
Album: A Night at the Opera
Cantor: Queen
Ano: 1975
Musica adicionada à biblioteca!

Opcao: 1
Nome: Smells Like Teen Spirit
Genero: Grunge
Duracao: 301
Album: Nevermind
Cantor: Nirvana
Ano: 1991
Musica adicionada à biblioteca!

Opcao: 2
Nome para buscar: Bohemian Rhapsody
Musica encontrada: Bohemian Rhapsody (Queen, 1975) [355s]
Exemplo 2: Criar e Tocar uma Playlist
Opcao: 4
Nome da musica para inserir na playlist: Bohemian Rhapsody
Musica inserida na playlist!

Opcao: 4
Nome da musica para inserir na playlist: Smells Like Teen Spirit
Musica inserida na playlist!

Opcao: 6
Tocando playlist...
Bohemian Rhapsody (Queen, 1975) [355s]
Smells Like Teen Spirit (Nirvana, 1991) [301s]
Exemplo 3: Usar o Histórico e Exportar a Biblioteca
Após tocar a playlist no exemplo anterior, o histórico conterá as duas músicas.

Opcao: 8
Quantidade: 2
Tocando as ultimas 2 musicas do historico...
Smells Like Teen Spirit (Nirvana, 1991) [301s]
Bohemian Rhapsody (Queen, 1975) [355s]

Opcao: 9
Salvo em musicas.txt
Após a exportação, um arquivo musicas.txt será criado no mesmo diretório com o seguinte conteúdo:

Nome: Bohemian Rhapsody
Genero: Rock
Duracao: 355
Album: A Night at the Opera
Cantor: Queen
Ano: 1975
--------------------
Nome: Smells Like Teen Spirit
Genero: Grunge
Duracao: 301
Album: Nevermind
Cantor: Nirvana
Ano: 1991
--------------------