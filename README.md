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
Entre no repositório, execute o comando ```./jogo``` após o comando citado acima (no Terminal).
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
Desenvolvimento do módulo do jogador (movimentação, controle de limites e atualização da posição do personagem) e desenvolvimento do módulo de eventos e interface (lógica de energia, interação com os itens do mapa e a renderização dos menus do jogo). Na main.c, cuidou do desenvolvimento da estrutura das telas e controle de estados. (Também responsável pelo os slides de apresentação).

_Relatório realizado em colaboração por ambos._

### Extensões:
Não utilizamos extensões.

### Limitações conhecidas:
Se o mapa passa do tamanho indicado no código (definido no jogo.h, especificamente nas constantes `MAX_LINHAS` (20) e `MAX_COLUNAS` (40), ele não será carregado.
A validação do arquivo do mapa (mapa1.txt) precisa conter a dimensão exata e correta dita no cabeçalho e todas as linhas com a largura especificada no código. Caracteres inválidos ou linhas incompletas resultam na rejeição do mapa.
A janela gráfica do Raylib já foi definida na inicialização do jogo, então não é possível mudar redimensionar em tempo de execução.

## Caminho de vitória:
Caminhe três vezes para a direita, duas vezes para baixo, duas vezes para a direita. duas vezes para cima, quatro vezes para direita, duas vezes para baixo, duas vezes para esquerda, duas vezes para baixo, duas vezes para direita, duas vezes para baixo, uma vez para esquerda. Agora uma vez para a direita, duas vezes para cima, duas vezes para a esquerda, duas vezes para cima, duas vezes para direita, duas vezes para cima e seis vezes para direita. Nesse trajeto, foi pego 3 cristais, uma recuperação e um evento especial, sobrando 1 de energia.

## Testes Executados e os seus Resultados:

| TESTE | COMO TESTAMOS | RESULTADO ESPERADO | STATUS FINAL |
| :---- | ------------- | ------------------ | -----------: |
| Carregamento do mapa válido | Usamos a condição do `if (arquivo == NULL)` para verificar se o arquivo do mapa abria corretamente. Se abriu corretamente sem nenhum erro, a janela abre, se não, aparece a mensagem `Mapa com falha! Encerrando...`. Para testar na prática, usamos o comando do terminal (dito acima na sessão _Comando_), depois o `/jogo` | Abrir a janela corretamente, carregando o mapa exibindo a matriz e o HUD. | Aprovado. |
| Validação do mapa inválido | Para verificar se a mensagem de erro aparece corretamente na tela de forma segura, mudamos o nome do arquivo do mapa (originalmente como `mapa1.txt`) para um nome de teste que NÃO seja `mapa1.txt`, usando o comando mv diretamente do terminal do projeto. | Aparecer o aviso de `Mapa com falha! Encerrando...` no Terminal. | Aprovado. |
| Colisão com obstáculos | Para testar, tentamos mover o jogador contra a parede, para ver se ele respeita o limite da matriz ou se ultrapassa. | Ao tentar passar do limite, o jogador é bloqueado de passar e aparece o aviso `Caminho bloqueado por uma parede!` em amarelo. | Aprovado. |
| Movimento válido em caminho livre | Pressionamos as teclas que escolhemos de movimentação em direção aos caminhos livres do mapa. | Ao jogador andar, ele deve seguir o caminho normalmente sem travar ou se prender; a posição dele deve atualizar e a energia deve diminuir a cada turno (com o comportamento da energia diminuir -1 a cada turno e o turno aumentar +1 a cada passo). | Aprovado. |
| Coleta de cristais | Movemos o jogador sobre a figura do cristal. | Ao jogador passar sobre o cristal, o contador de cristais deve aumentar e o ícone do cristal coletado irá sumir, sendo substituído pelo o ícone do caminho livre. | Aprovado. |
| Recuperação de energia | Movemos o jogador sobre a figura da recuperação. | Ao jogador passar sobre a recuperação, deve somar a energia da recuperação com a energia que o jogador já obteve e ícone da recuperação coletada irá sumir, sendo substituído pelo o ícone de caminho livre. | Aprovado. |
| Armadilha e evento especial | Movemos o jogador sobre a figura de eventos e sobre a figura de armadilha. | Para ambos, quando o jogador passar pelo o ícone correspondente, irá ocorrer uma subtração da energia que perdeu com a nergia que o jogador já obteve e (independente do ícone, A ou E) irá ser substituído pelo o ícone de caminho livre. | Aprovado. |
| Tentativa de saída antecipada | Movemos o jogador até a saída sem coletar os 3 cristais obrígatórios | Mensagem de aviso na tela de `Você ainda não possui cristais suficientes!` junto com a especificação de quantos cristais faltam para cumprir a meta. | Aprovado. |
| Tela de desistência | Pressionamos o botão Q no teclado durante a execução do jogo. | Mostrar a tela de fim, perguntando se o usuário realmente quer desistir da partida. | Aprovado.
| Tela de derrota | Realizamos movimentos aleatórios, dando contornos maiores pelo o mapa e pegando mais eventos especiais/armadilhas até a energia do jogador acabar. | Mostrar uma tela demonstrando derrota com as informações obtidas da partida. | Aprovado. |
| Tela de vitória | Fizemos uma partida coletando corretamente a meta de cristais e chegando ao ponto de chegada do mapa com energia suficiente. | Mostrar uma tela demonstrando vitória com as informações obtidas da partida. | Aprovado. |
| Reiniciar a partida | Pressionamos a tecla R durante a execução da partida e também nas telas de fim (derrota, desistência e vitória). | Se for durante uma partida, irá aparecer uma mensagem de confirmação perguntando se o usuário quer reiniciar a partida e avisando a perda do progresso até aquele momento; e se for em uma das telas finais, simplesmente a tela irá mudar para o momento inicial do jogo com o jogador no bloco de partida. | Aprovado. |
| Encerramento | Pressionamos a tecla Q em uma das telas de fim do jogo. | O jogo fechará. | Aprovado. |











