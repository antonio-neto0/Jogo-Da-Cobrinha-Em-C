#  Snake Game (Jogo da Cobrinha) em C

Projeto desenvolvido em linguagem **C** para o curso de **Engenharia da Computação** no **IFPB**. O jogo implementa a mecânica clássica do *Snake Game* diretamente no terminal do Windows, utilizando **Listas Duplamente Encadeadas** e alocação dinâmica de memória para controlar o corpo, o crescimento e a inversão de movimento da cobra.

---

##  Funcionalidades e Mecânicas

* **Níveis de Dificuldade:** Permite escolher entre três velocidades de execução antes do início das partidas:
  * `1` — **Fácil** (400 ms por frame)
  * `2` — **Médio** (200 ms por frame)
  * `3` — **Difícil** (50 ms por frame)
* **Sistema de 3 Tentativas e Recorde:** O jogador possui **3 chances** seguidas para acumular a maior pontuação possível, com exibição em tempo real da pontuação atual e do recorde da sessão.
* **Fruta Comum (`@`):** Aumenta o tamanho da cobra em 1 segmento e soma **+1 ponto**.
* **Fruta Especial (`$`):** Surge aleatoriamente no mapa (chance de 1 em 30 por ciclo), concede **+10 pontos** e **inverte o sentido da cobra** (a cauda passa a ser a cabeça e vice-versa).
* **Telas em ASCII Art:** Interface modularizada (`telas.h`) com banners de início, apresentação de regras, contagem regressiva (`3`, `2`, `1`), vitória e *Game Over*.
* **Condição de Vitória:** O jogador vence a partida ao preencher toda a área útil do tabuleiro (`18x18` = **324 segmentos**).

---

##  Estruturas de Dados e Algoritmos Aplicados

O grande diferencial técnico deste projeto é o gerenciamento de memória e ponteiros em C:

* **Lista Duplamente Encadeada (`struct sNODE`):** Cada segmento do corpo da cobra é um nó alocado dinamicamente (`malloc`) contendo coordenadas `(x, y)` e ponteiros para o nó anterior (`*ant`) e próximo (`*prox`).
* **Inversão de Sentido em O(1) (`cabecaAtiva`):** Graças à lista duplamente encadeada e à flag `cabecaAtiva` (`0` = início, `1` = fim), ao comer a fruta especial `$` a cobra inverte sua direção instantaneamente sem precisar realocar ou percorrer toda a lista.
* **Detecção de Colisão:** Verifica impactos contra as paredes da matriz `20x20` (`#`) e autocolisão percorrendo os nós da lista (`posicaoNaCobra`).
* **Leitura Assíncrona de Teclado:** Uso de `kbhit()` e `getch()` (`conio.h`) para capturar os comandos `W`, `A`, `S`, `D` sem interromper o loop principal do jogo.
* **Gerenciamento de Memória:** Liberação completa dos nós alocados (`free`) ao final de cada tentativa através da função `liberar()`.

---

##  Controles

| Tecla | Direção |
| :---: | :--- |
| **`W`** | Mover para cima |
| **`S`** | Mover para baixo |
| **`A`** | Mover para a esquerda |
| **`D`** | Mover para a direita |

---

##  Tecnologias e Bibliotecas Utilizadas

* **Linguagem:** C (C99/C11)
* **Bibliotecas Padrão:** `<stdio.h>`, `<stdlib.h>`, `<time.h>`
* **Bibliotecas de Sistema (Windows):** `<conio.h>` (leitura de teclado sem buffer) e `<windows.h>` (`Sleep()`)
* **Arquivos do Projeto:**
  * `main.c` — Lógica principal, estrutura de dados, movimentação e renderização.
  * `telas.h` — Cabeçalho contendo as telas e artes ASCII do jogo.

---

##  Como Compilar e Executar

> **Nota:** Como o projeto utiliza `<conio.h>`, `<windows.h>` e `system("cls")`, ele deve ser compilado e executado em ambiente **Windows**.

1. Clone este repositório:
   ```bash
   git clone https://github.com/antonio-neto0/Jogo-Da-Cobrinha-Em-C.git
   ```
2. Acesse a pasta do projeto:
   ```bash
   cd Jogo-Da-Cobrinha-Em-C
   ```
3. Compile o código usando o **GCC (MinGW)**:
   ```bash
   gcc main.c -o snake.exe
   ```
4. Execute o jogo no terminal:
   ```bash
   snake.exe
   ```

---

##  Demonstração no Terminal

```text
####################
#                  #
#       @          #
#                  #
#      ooO         #
#                  #
#            \$     #
#                  #
####################
Pontuacao: 12 Record: 15
```

---

##  Autor

Desenvolvido por **Antonio João da Silva Neto**  
Estudante de Engenharia da Computação — IFPB  
[LinkedIn](https://www.linkedin.com/in/antonio-neto0/) | [GitHub](https://github.com/antonio-neto0)
