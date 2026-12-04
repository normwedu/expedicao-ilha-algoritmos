# EXPEDIÇÃO NA ILHA DOS ALGORITMOS

## Identificação dos criadores do jogo:
**Nome:** Eduarda de Abreu Judes.
**Cartão:** 619696

**Nome:** Theo Souza Pereira.
**Cartão:** 619690

## Compilação e Execução:
### Interface:
Raylib
### Comando:
```gcc -std=c11 -Wall -Wextra -o jogo *.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11```
### Como executar:
Entre no repositório, execute o comando ```./jogo``` após o comando citado acima.
### Tamanho necessário para abrir a janela do jogo:
576 x 320


## Comando e Eventos:
### Teclas de movimentação:
W, S, A, D
### Eventos e seus efeitos:
**Recuperação (R):** Ao pegar, o jogador recebe +9 de energia.

**Armadilha (A):** Ao pegar, o jogador perde -5 de energia.

**Evento Especial (E):** Ao pegar, o jogador perde -8 de energia.

## Divisão de responsabilidades, Extensões e Limitações conhecidas:
### Divisão de responsabilidades:
#### **Eduarda de Abreu Judes** - Implementação: jogo.h, mapa.c, mapa1.txt e parte da main.c:
Definição da arquitetura global e cabeçalho principal e desenvolvimento do módulo do mapa (como leitura do arquivo de texto, validação de dimensões, verificação dos elementos e renderização do terreno do Raylib). Na main.c, cuidou da parte do laço principal e fluxo de execução. (Também responsável pelo o documento README).
#### **Theo Souza Pereira** - Implementação: jogador.c, eventos.c e parte da main.c:
Desenvolvimento do módulo do jogador (movimentação, controle de limites e atualização da posição do personagem) e desenvolvimento do módulo de eventos e interface (lógica de energia, interação com os itens do mapa e a renderização dos menos do jogo). Na main.c, cuidou do desenvolvimento da estrutura das telas e controle de estados. (Também responsável pelo os slides de apresentação).

Situação relatótio [atualizar]

### Extensões:
Não utilizamos extensões.

### Limitações conhecidas:
Se o mapa passa do tamanho indicado no código (definido no jogo.h, especificamente nas constantes `MAX_LINHAS` (20) e `MAX_COLUNAS` (40), ele não será carregado.
A validação do arquivo do mapa (mapa1.txt) precisa conter a dimensão exata e correta dita no cabeçalho e todas as linhas com a largura especificada. Caracteres inválidos ou linhas incompletas resultam na rejeição do mapa.
A janela gráfica do Raylib já foi definida na inicialização do jogo, então não é possível mudar redimensionar em tempo de execução.

## Caminho de vitória:
Caminhe três vezes para a direita, duas vezes para baixo, duas vezes para a direita. duas vezes para cima, quatro vezes para direita, duas vezes para baixo, duas vezes para esquerda, duas vezes para baixo, duas vezes para direita, duas vezes para baixo, uma vez para esquerda. Agora uma vez para a direita, duas vezes para cima, duas vezes para a esquerda, duas vezes para cima, duas vezes para direita, duas vezes para cima e seis vezes para direita. Nesse trajeto, foi pego 3 cristais, uma recuperação e um evento especial, sobrando 1 de energia.









