
#include "eventos.h"
#include "raylib.h"


void verificar_evento(Jogador *jogador, Jogo *jogo)
//essa função verifica se o jogador está em cima de algum evento
// os ponteiros permitem acessar e modificar as informações do personagem e mapa
{
    int coluna = (int)(jogador->posicao_personagem.x + 16) / 32;
    //calcula a coluna do mapa que o jogador está, o x + 16 é usado pra considerar o centro do nosso quadrado
    //e divide por 32 pra converter os pixels
    int linha = (int)(jogador->posicao_personagem.y + 16) / 32;
// mesma coisa só com a linha
    if (linha < 0 || linha >= 10 ||
        coluna < 0 || coluna >= 18)
    {
        return;
    }
//verifica se a posição calculada tá dentro dos limites no mapa que declaramos, se estiver fora, a função é encerrada
    // o return volta sem nada pois é uma função void
    char evento = jogo->mapa[linha][coluna];
//variavel responsavel por receber os eventos e receber o conteudo da posição atual do personagem na matriz do mapa
    if (evento == 'C') // se o evento for coletar um cristal
    {
        jogo->cristais++; //aumenta o número de cristais coletados
        jogo->mapa[linha][coluna] = '.'; //substitui o espaço do cristal por um vazio
    }
    else if (evento == 'R') //se evento for recuperação
    {
        jogador->energia += 9; //adiciona mais 9 de energia
        jogo->mapa[linha][coluna] = '.'; 
    }
    else if (evento == 'A') //se evento for armadilha
    {
        jogador->energia -= 5; // retira 5 de energia do personagem
        jogo->mapa[linha][coluna] = '.';
    }
    else if (evento == 'E') //se evento for surpresa
    {
        jogador->energia -= 8; //retira 8 de energia do personagem
        jogo->mapa[linha][coluna] = '.';
    }
}

void desenhar_eventos(Jogo *jogo)
//função que coloca os formatos e cores dos eventos no mapa
{
    int linha, coluna;
    //controla a posição dos eventos no mapa

    for (linha = 0; linha < 10; linha++)
        //laço de repetição que começa em 0 e continua até a linha for 10 (tamanho imposto no mapa)
    {
        for (coluna = 0; coluna < 18; coluna++)
            //mesma coisa, só que com as colunas
        {
            int x = coluna * 32;
            int y = linha * 32;
            //calcula a posição de pixels de cada celula e multiplica por 32 que é o número de pixels.

            if (jogo->mapa[linha][coluna] == 'C')
            {
                DrawCircle(x + 16, y + 16, 8, GOLD);
            }
            else if (jogo->mapa[linha][coluna] == 'R')
            {
                DrawRectangle(x, y, 32, 32, GREEN);
            }
            else if (jogo->mapa[linha][coluna] == 'A')
            {
                DrawRectangle(x, y, 32, 32, RED);
            }
            else if (jogo->mapa[linha][coluna] == 'E')
            {
                DrawCircleLines(x + 16, y + 16, 12, PURPLE);
            }
            //declara a cor, formato, letra para o mapa.txt e declara a posição horizontal e vertical.
        }
    }
}

