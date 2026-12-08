#ifndef JOGO_H
#define JOGO_H
#define MAX_LINHAS 20
#define TAMANHO 32
#define MAX_COLUNAS 40
#define COR_AREIA (Color){ 236, 214, 160, 255 }
#define COR_AGUA (Color){ 64, 156, 200, 255 }

typedef struct
{
    char mapa[MAX_LINHAS][MAX_COLUNAS];
    int linhas;
    int colunas;
    int JogadorLinha;
    int JogadorColuna;
    int cristais;
    int MetaCristais;
    int energia;
    int sair;
    int totalCristais;
    int venceu;
    float avisoSaida;
    const char *mensagem;
    float tempoMensagem;
} Jogo;

int carregar_mapa(const char *carregaMapa, Jogo *j);
void desenhar_mapa(Jogo *j);


#endif
