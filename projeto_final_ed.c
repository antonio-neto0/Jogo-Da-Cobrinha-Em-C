#include <stdio.h>
#include <stdlib.h>
#include "telas.h"
#include <conio.h>
#include <time.h>
#include <windows.h>

char telaJogo[20][20];
char labirinto[20][20] = 
{
    "####################",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "#                  #",
    "####################"
};

struct sNODE{
    
    int x, y;
    struct sNODE *ant, *prox;
};

struct COBRA
{
    struct sNODE *ini, *fim;
    int dx, dy; //direcao cabeca
    int cabecaAtiva; // 0 a caebca eh ini e 1 eh fim 
    int tam;
};


//coord maca
int macax = -1;
int macay = -1;


//coord especial
int especialAtiva = 0;
int especialx = -1;
int especialy = -1;

//jogo
int pontos = 0;
int gameover = 0;
int venceu = 0;
int record = 0;

struct sNODE *criarNo(int x, int y);
struct sNODE *pegarCauda(struct COBRA *cobra);
struct sNODE *pegarCabeca (struct COBRA *cobra);
void inserirNo(struct COBRA *cobra, int x, int y);
void remover(struct COBRA *cobra);
int posicaoNaCobra (struct COBRA *cobra, int x, int y);
void inverter (struct COBRA *cobra);
void liberar (struct COBRA *cobra);
void iniciarCobra(struct COBRA *cobra);
void sortearPosicao (struct COBRA *cobra, int *x, int *y);
void desenharTela(struct COBRA *cobra);
void lerTecla(struct COBRA *cobra);
void moverCobra(struct COBRA *cobra);
void sortearEspecial (struct COBRA *cobra);


int main() {
    char c, d, e;
    int nivel, vel;
    
    srand(time(NULL));

    tela_ini();

    printf("Aperte ENTER para proxima tela!\n");
    scanf("%c", &c);
    system("cls");

    tela_apresentacao();
    printf("\nAperte ENTER para proxima tela!\n");
    scanf("%c", &d);

    system("cls");
    
    tela_vel();
    scanf("%d", &nivel);

    while (nivel != 1 && nivel != 2 && nivel != 3){
        printf("Voce digitou um numero invalido, por favor tente de novo!\n");
        scanf("%d", &nivel);
    }

    if (nivel == 1){
        vel = 400;
    }
    else if(nivel == 2){
        vel = 200;
    }
    else if (nivel == 3)
    {
        vel = 50;
    }

    for (int i = 3; i > 0; i--){

        system("cls");
        if(i!= 1){
            printf("Chance %d", i);
        }
        else{
            printf("SUA ULTIMA CHANCE!");
        }
        Sleep(2000);
        system("cls");
        tela_3();
        Sleep(1000);
        system("cls");
        tela_2();
        Sleep(1000);
        system("cls");
        tela_1();
        Sleep(1000);
        system("cls");

        struct COBRA cobra;
        iniciarCobra(&cobra);

        sortearPosicao(&cobra, &macax, &macay);
        desenharTela(&cobra);

        while (!gameover && !venceu)
        {
            lerTecla(&cobra);
            moverCobra(&cobra);

            if (cobra.tam == 324){
                venceu = 1;
            }

            if(!gameover){
                sortearEspecial(&cobra);
                desenharTela(&cobra);
                Sleep(vel);
            }
        }
        if (pontos > record){
            record = pontos;
        }
        pontos = 0;
        gameover = 0;

        liberar(&cobra);
        system("cls");
    }

    system("cls");

    if (venceu){
        tela_venceu();
    }
    else{
        tela_fim_jogo();
    }

    printf("\nSeu record foi %d pontos.\n", record);

    scanf(" %c", &e);
    

    return 0;
}

//criacao do novo no

struct sNODE *criarNo(int x, int y)
{
    struct sNODE *novo = (struct sNODE*) malloc(sizeof(struct sNODE));
    novo->x = x;
    novo->y = y;
    novo->ant = NULL;
    novo->prox = NULL;

    return novo;
}

//qual a cabeca
struct sNODE *pegarCabeca (struct COBRA *cobra)
{
    if (cobra->cabecaAtiva == 0){
        return cobra->ini;
    }
    else{
        return cobra->fim;
    }
}

//retorna a cauda
struct sNODE *pegarCauda(struct COBRA *cobra)
{
    if(cobra->cabecaAtiva == 0){
        return cobra->fim;
    }else{
        return cobra->ini;
    }
}

//quando a cobra comer
void inserirNo(struct COBRA *cobra, int x, int y){
    struct sNODE *novo = criarNo(x, y);

    if(cobra->cabecaAtiva == 0){
        novo->prox = cobra->ini;
        cobra->ini->ant = novo;
        cobra->ini = novo;
    }
    else{
        novo->ant = cobra->fim;
        cobra->fim->prox = novo;
        cobra->fim = novo;
    }
    cobra->tam++;

}
//remove a cauda da cobra
void remover(struct COBRA *cobra)
{
    struct sNODE *aux;
    if (cobra->cabecaAtiva == 0)
    {
        aux = cobra->fim;
        cobra->fim = cobra->fim->ant;
        cobra->fim->prox = NULL;
    }
    else
    {
        aux = cobra->ini;
        cobra->ini = cobra->ini->prox;
        cobra->ini->ant = NULL;
    }

    cobra->tam--;
    free(aux);
}

//verificar se a posicao esta na cobra
int posicaoNaCobra (struct COBRA *cobra, int x, int y){
    struct sNODE *aux = cobra->ini;

    while (aux != NULL)
    {
        if (aux->x == x && aux->y == y){
            return 1;
        }
        
        aux = aux->prox;
    }

    return 0;
    
}

//inverte sentido da cobra
void inverter (struct COBRA *cobra)
{
    if (cobra->cabecaAtiva == 0){
        cobra->cabecaAtiva = 1;
    }
    else{
        cobra->cabecaAtiva = 0;
    }

    struct sNODE *cabeca = pegarCabeca(cobra);
    struct sNODE *vizinho;

    if (cobra->cabecaAtiva == 0){
        vizinho = cabeca->prox;
    }else{
        vizinho = cabeca->ant;
    }

    cobra->dx = cabeca->x -vizinho->x;
    cobra->dy = cabeca->y - vizinho->y;
}


void liberar (struct COBRA *cobra)
{
    struct sNODE *aux = cobra->ini;
    struct sNODE *aux2 = NULL;

    while (aux!= NULL)
    {
        aux2 = aux;
        aux = aux->prox;
        free(aux2);
    }
    
    cobra->ini = cobra->fim = NULL;
    cobra->tam = 0;
}

//cobra comeca com 3 nos
void iniciarCobra(struct COBRA *cobra){
    cobra->ini = criarNo(9,9);
    cobra->tam = 1;
    cobra->dx = 0;
    cobra->dy=1;
    cobra->cabecaAtiva = 0;
    cobra->fim = cobra->ini;
    
    for (int i = 8; i > 6; i--)
    {
        struct sNODE *novo = criarNo (9, i);
        novo->ant = cobra->fim;
        cobra->fim->prox = novo;
        cobra->fim = novo;
        cobra->tam++;
    }
    
}

//sortear uma posicao livre no tabuleiro

void sortearPosicao (struct COBRA *cobra, int *x, int *y)
{
    int l;
    int c;

    l = 1 + rand()%18;
    c = 1 + rand() %18;

    while (posicaoNaCobra(cobra, l, c) || (macax == l && macay == c) || (especialAtiva && especialx == l && especialy == c))
    {
        l = 1 + rand()%18;
        c = 1 + rand()%18;        
    }
    
    *x = l;
    *y = c;

}

//desenhando a tela do jogo
void desenharTela(struct COBRA *cobra){

    for (int i = 0; i < 20; i++){

        for (int j = 0; j < 20; j++){
        
            telaJogo[i][j] = labirinto[i][j];
        }
    }
    
    struct sNODE *aux = cobra->ini;

    while (aux!=NULL)
    {
        telaJogo[aux->x][aux->y] = 'o';
        aux = aux->prox;
    }
    
    struct sNODE *cabeca = pegarCabeca(cobra);
    telaJogo[cabeca->x][cabeca->y] = 'O';

    telaJogo[macax][macay] = '@';

    if (especialAtiva)
    {
        telaJogo[especialx][especialy] = '$';
    }
    
    system("cls");

    for (int k= 0; k < 20; k++){
        for(int l = 0; l <20; l++){
            putchar(telaJogo[k][l]);
        }
        printf("\n");
    }

    printf("Pontuacao: %d Record: %d", pontos, record);
}

//direcionamento da cobra

void lerTecla(struct COBRA *cobra)
{
    int antigox = cobra->dx;
    int antigoy = cobra->dy;
    
    while (kbhit())
    {
        char dir = getch();
        if (dir == 'w' && antigox != 1){
            cobra->dy = 0;
            cobra->dx = -1;
        }
        else if (dir == 's' && antigox != -1)
        {
            cobra->dy = 0;
            cobra->dx = 1;
        }
        else if (dir == 'a' && antigoy != 1)
        {
            cobra->dy = -1;
            cobra->dx = 0;
        }
        else if (dir == 'd' && antigoy != -1)
        {
            cobra->dy = 1;
            cobra->dx = 0;
        }
        
        
    }
    
}

//movimentacao e colisao
void moverCobra(struct COBRA *cobra)
{
    struct sNODE *cabeca = pegarCabeca(cobra);
    int novox = cobra->dx + cabeca->x;
    int novoy = cobra->dy + cabeca->y;

    if (labirinto[novox][novoy] == '#')
    {
        gameover = 1;
        return;
    }
    
    int comeuMaca = (macax == novox && macay == novoy);
    int comeuEspecial = (especialAtiva && especialx == novox && especialy == novoy);

    if (!comeuMaca){
        remover(cobra);
    }

    if (posicaoNaCobra(cobra, novox, novoy)){
        gameover = 1;
        return;
    }

    inserirNo(cobra, novox, novoy);

    if (comeuMaca){
        pontos++;
        sortearPosicao(cobra, &macax, &macay);
    }

    if(comeuEspecial){
        pontos = pontos + 10;
        especialAtiva = 0;
        inverter(cobra);
    }

}

//sortear se a fruta especial aparecera
void sortearEspecial (struct COBRA *cobra){
    
    if (!especialAtiva){

        if ((rand()%30 == 0)){

            sortearPosicao(cobra, &especialx, &especialy);
            especialAtiva = 1;

        }
    }
}




