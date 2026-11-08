#include "jogador.h"
#include "jogo.h"
#include <stdio.h>
//inclusão de bibliotecas. stdio.h foi adicionado para ver se a tecla R funciona, jogador.h e jogo.h sendo chamados para as funções das outras pastas conseguirem funcionar de acordo com oq foi declarado aqui.
//void não retorna nenhum valor.
void iniciar_jogador(Jogador * jogador, Jogo *jogo) //(Jogador * jogador, Jogo *jogo) ambos recebem um ponteiro para a estrutura tanto do jogo quanto do jogador, assim como é um ponteiro, podemos modificar os dados do jogo e do jogador por aqui.

{
    jogador->posicao_personagem.x = jogo->JogadorColuna * 32; //acessa a horizontal (X) do nosso personagem, a jogador coluna pega onde o personagem começa no mapa e multiplica por 32, numero de pixels por bloco
    jogador->posicao_personagem.y = jogo->JogadorLinha * 32; //mesma coisa, só que na vertical (Y). jogador linha representa onde é a posição inicial do personagem.
    jogador -> cor =BLUE; //definição da cor do nosso personagem.
    jogador->ultimaColuna = jogo->JogadorColuna; // ultima coluna verifica onde foi o ultimo lugar que o jogador foi e atualiza o jogador coluna.
    jogador->energia = ENERGIA; // define a energia inicial do nosso jogador
jogador->ultimaLinha = jogo->JogadorLinha; //ultima linha verifica onde foi o ultimo lugar que o jogador foi e atualiza a jogador coluna 
    jogador->reiniciar = 0; //variavel inicializada para o uso. como não tá sendo usada no momento, tá zerada. é chamada pela tecla R
jogador->sair = 0; //mesma coisa, apertando Q o jogo é finalizado.

    }

// o static faz com que  a gente possa usar essa função só neste arquivo, ambos x e y sao floats pra receberem valores decimais e não apenas inteiros
static int posicao_valida(float x, float y, Jogo *jogo) //por ultimo, jogo *jogo recebe o ponteiro para o mapa.
{
    int coluna_esquerda = (int)(x + 6) / 32; // o x + 6 coloca o ponto de verificação da colisão para dentro do nosso personagem e divide por 32 devido ao numero de pixels na coluna do mapa
    int coluna_direita = (int)(x + 26) / 32; // mesma coisa, só que os 26 pixels são para a direita para ajustar a colisão do quadrado

    int linha_superior = (int)(y + 6) / 32; // calcula a linha do mapa que corresponde a parte de cima da colisão
    int linha_inferior = (int)(y + 26) / 32; // calcula a parte inferior da area de colisão.

    if (x < 0 || y < 0 ||
        x + 32 > 576 || y + 32 > 320)

        //isso na teoria é pra verificar se o personagem tá tentando ultrapassar os limites da janela.
        //x < 0 ultrapassou a esquerda, y < 0 ultrapassa o topo
        // x + 32 > 576 ultrapassa a direita, y + 32 > 320: ultrapassa a parte inferior
        //dado o operador ou, se algi,a dessas condições for verdade, a posiçao é invalida e nosso boneco não vai prosseguir.
    {
        return 0;
    }
    //retorna 0 informando que a posição não era permitida

    //esse bloco abaixo verifica a parede e suas colisões, o == # verifica se a posição tem alguma parede
    // já a linha e coluna acessa uma posição especifica da nossa matriz
    if (jogo->mapa[linha_superior][coluna_esquerda] == '#' ||
        jogo->mapa[linha_superior][coluna_direita] == '#' ||
        jogo->mapa[linha_inferior][coluna_esquerda] == '#' ||
        jogo->mapa[linha_inferior][coluna_direita] == '#')
    {
        return 0;
    }
    //essa condição retorna zero caso voce venha a colidir com uma parede, se não o return 1 verifica que todas as condições 
    // são falsas e ele prossegue.

    return 1;
}


//mesma coisa o void, nao retorna nenhum valor e nossos ponteiros recebem os dados dos seus respectivos.

  void atualizar_jogador(Jogador *jogador, Jogo *jogo)
{

    float velocidade = 200.0f * GetFrameTime();
// o float faz com que os numeros sejam decimais, os 200.0f é a velocidade de referencia
    //e o frametime é a função do raylib que retorna o tempo em segundos
    // a multiplicação faz com que a movimentação continue proporcional, sem que ela dependa da quantidade de quadros por segundo.
    float horizontalX = jogador->posicao_personagem.x;
    //cria uma variavel temporaria que recebe a posição horizontal do personagem
    float verticalY = jogador->posicao_personagem.y;
    //mesma coisa, só que na vertical

  if (IsKeyDown(KEY_D))
{
    horizontalX += velocidade;
}
else if (IsKeyDown(KEY_A))
{
    horizontalX -= velocidade;
}
else if (IsKeyDown(KEY_S))
{
    verticalY += velocidade;
}
else if (IsKeyDown(KEY_W))
{
    verticalY -= velocidade;
}

    //todas servem a mesma função, verificar se as teclas em questão estão sendo pressionadas.
    // dependendo da direção, só muda se é vertical ou horizontal
    //o else if é usado em especifico para podermos usar só uma tecla por vez
    if (IsKeyPressed(KEY_R))
{
    jogador->reiniciar = 1;
    printf("Reiniciando.\n");
}

if (IsKeyPressed(KEY_Q))
{
    jogador->sair = 1;
}

    //ambas são condições já chamadas lá em cima.
    //se R é pressionado, ele reinicia, se q é pressionado, o jogador sai da partida
if (posicao_valida(horizontalX, jogador->posicao_personagem.y, jogo))
    //aqui é verificado se o movimento na horizontal é permitido
    //a posiçao valida é chamada e o codigo passa a nova posição X e a posição Y
{
    jogador->posicao_personagem.x = horizontalX;
}
    //se for valido, atualiza a posição do personagem, se não, ele continua onde tá

if (posicao_valida(jogador->posicao_personagem.x, verticalY, jogo))
{
    jogador->posicao_personagem.y = verticalY;
}
// mesma coisa que acima, só que para a movimentação vertical
int coluna = (int)(jogador->posicao_personagem.x + 16) / 32;
//calcula a coluna atual do personagem no mapa.
    // o x + 16 considera o centro do personagem, converte para int e divide para 32 para transformar a posição em pixels em
    // uma coluna da matriz

    
int linha = (int)(jogador->posicao_personagem.y + 16) / 32;
//mesma coisa, só que com as linhas.

    
if (coluna != jogador->ultimaColuna ||
    linha != jogador->ultimaLinha)
    //aqui verifica se o personagem mudou de coluna ou linha
{
    jogador->energia -= 1;

    jogador->ultimaColuna = coluna;
    jogador->ultimaLinha = linha;
    //se sim, perde um de energia e atualiza a coluna e linha.
}

}
    void desenhar_jogador(Jogador *jogador)

//função responsavel por desenhar o nosso personagem na tela, guardando todas as infos dele.
{
    DrawRectangle(
        (int)jogador->posicao_personagem.x,
        (int)jogador->posicao_personagem.y,
        32,
        32,
        //define a posição vertical e horizontal e define a altura e largura como 32 pixels para ambos
        BLUE
        //cor do personagem.
    );
}
