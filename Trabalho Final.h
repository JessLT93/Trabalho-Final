#ifndef TrabalhoFinal_H
#define TrabalhoFinal_H

#include "raylib.h"
#include <stdio.h>
#include <string.h>

//--------------------------------------------
// CONSTANTES


//CONSTANTES PARA JOGADOR
#define MAXNOMEJOGADOR 10
#define MAXNOMEARQUIVO 10
#define MAXJOGADORES 10

//OUTRAS
#define OPCOES 4
#define LARGURA_MAPA 960
#define ALTURA_MAPA 800
#define TAM_LINHA 20
#define TAM_COL 24
#define TAM 40
#define MAXINIM 10
#define VEL_INI 5

//CONSTANTES PARA AVIÃO
#define LARGURA_SPRITE 40
#define ALTURA_SPRITE 40
#define VEL_AVIAO -7

//CONSTANTES PARA TIROS
#define LARG_TIRO 5
#define COMPR_TIRO 10
#define MAXTIROS 45
#define VEL_TIRO -8

//--------------------------------------------
// ESTRUTURAS

typedef struct{
    char nomeJogador[MAXNOMEJOGADOR];
    int idJogador;
    int pontuacao;
}JOGADOR;

typedef struct{
    JOGADOR rankingJogadores[MAXJOGADORES];
}RANKING;

typedef struct{
    Vector2 posicao;
    int velocidade;
    bool ativo;
}TIRO;

typedef struct{
    Vector2 posicao;
    Texture2D esquerda;
    Texture2D direita;
    Texture2D explosao;
    float velocidade;
    bool ativo;
    int direcao;
}INIMIGO;

typedef struct{
    Vector2 posicao;
    Texture2D textura;
    bool ativo;
}PONTE;

typedef struct{
    Vector2 posicao;
    int velocidade;
    Texture2D centralizado;
    Texture2D curvaEsquerda;
    Texture2D curvaDireita;
    Texture2D explosao;
    bool ativo;
}AVIAO;

//--------------------------------------------
// PROTÓTIPOS:

int menu();

void novoJogo();

void salvaJogo();

JOGADOR criaJogador();

void carregarJogo();

void imprimeRanking(RANKING r);

TIRO CriarTiro(Vector2 origem);

void DispararTiro(TIRO tiros[], Vector2 origem);

void AtualizarTiro(TIRO *tiro); // Atualiza a posição e o estado do tiro

void DesenhaTiro(TIRO tiro);

void ColisaoTiroInimigo(JOGADOR *j, TIRO *t, char *mapa[ALTURA_MAPA][LARGURA_MAPA]);


//--------------------------------------------
// FUNÇÕES

JOGADOR criaJogador(char nomearquivo[]){
    JOGADOR j_return, j_aux;
    FILE *arq;
    long int tamanho;

    if((arq = fopen(nomearquivo, "ab+")) == NULL)
        printf("Erro ao tentar abrir arquivo.\n");
    else{
        printf("Informe seu nome: ");
        fgets(j_return.nomeJogador, MAXNOMEJOGADOR + 2, stdin);
        j_return.nomeJogador[strlen(j_return.nomeJogador) - 1] = '\0';

        fseek(arq, 0, SEEK_END);
        tamanho = ftell(arq);

        if(tamanho == 0)
            j_return.idJogador = 1;
        else{
            //aponta para o último jogador salvo
            fseek(arq, -sizeof(JOGADOR), SEEK_END);

            //atribui o inteiro seguinte ao id de j_return
            if(fread(&j_aux, sizeof(JOGADOR), 1, arq) == 1)
                j_return.idJogador = j_aux.idJogador + 1;
            else{
                printf("Erro ao ler ultimo registro.\n");
                j_return.idJogador = -1;
            }
        }
    }
    fclose(arq);
    j_return.pontuacao = 0;

return j_return;
}

//----------------//
int menu(){

int estado = 0;
    int opcaoSelecionada = 0, posicaoY;
    char nomeJogo[50] = "RIVER INF";
    char inicioJogo[150] = "Pressione Enter para iniciar";
    char novoJogo[50] = "Novo jogo";
    char carregaJogo[50] = "Carregar jogo";
    char rankingJogo[50] = "Ranking";
    char sairJogo[50] = "Sair";

        //InitWindow(LARGURA_MAPA, ALTURA_MAPA, "River INF");
        //SetTargetFPS(60);


            while (estado == 0){
                // fazer uma confirmacao com esc depois !
                BeginDrawing();
                ClearBackground(DARKBLUE);
                DrawText(nomeJogo, 60, 300, 60, YELLOW);
                DrawText(inicioJogo, 15, 420, 30, YELLOW);

                // Opcoes:
                DrawText(novoJogo, 650, 200, 40, YELLOW);
                DrawText(carregaJogo, 650, 300, 40, YELLOW);
                DrawText(rankingJogo, 650, 400, 40, YELLOW);
                DrawText(sairJogo, 650, 500, 40, YELLOW);

                //  Onde esta o "quadradinho" de selecao
                posicaoY = 210 + opcaoSelecionada * 100;            // opcaoSelecionada eh a posicao de cada opcao no eixo Y (200, 300, 400...)
                DrawRectangle(610, posicaoY, 20, 20, YELLOW);

                EndDrawing();
                //se clicar seta para baixo ou "s"
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)){
                    opcaoSelecionada++;
                    //desloca o botão para o início caso ele ultrapasse a parte inferior da tela
                    if (opcaoSelecionada >= OPCOES)
                        opcaoSelecionada = 0;
                }else
                    //se clicar seta para cima ou "w"
                    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)){
                        opcaoSelecionada--;
                        //desloca o botão para o fim caso ele ultrapasse a parte superior da tela
                        if (opcaoSelecionada < 0)
                            opcaoSelecionada = OPCOES - 1;
                    }else
                        if (IsKeyPressed(KEY_ENTER)){

                            switch(opcaoSelecionada){
                                case 0:
                                    // novo jogo
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(novoJogo, 650, 200, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                                case 1:
                                    // carregar jogo
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(carregaJogo, 650, 300, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                                case 2:
                                    // ranking
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(rankingJogo, 650, 400, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                                case 3:
                                    // sair
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(sairJogo, 650, 500, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                            }
                        }
                    }

return opcaoSelecionada;
}

//----------------//

TIRO CriarTiro(Vector2 origem) {
    TIRO t;
    t.posicao = origem;
    t.velocidade = VEL_TIRO;
    t.ativo = true;

return t;
}

//----------------//

void DispararTiro(TIRO tiros[], Vector2 origem){

    for(int i = 0; i < MAXTIROS; i++){

        if(!tiros[i].ativo){
            tiros[i] = CriarTiro(origem);
            break;
        }
    }
}

//----------------//

void AtualizarTiro(TIRO *tiro) {

    if (tiro->ativo){
        tiro->posicao.y += tiro->velocidade;
        if (tiro->posicao.y < 0)
            tiro->ativo = false;
    }
}

//----------------//

void DesenhaTiro(TIRO tiro) {
    if (tiro.ativo)
        DrawRectangle(tiro.posicao.x, tiro.posicao.y, LARG_TIRO, COMPR_TIRO, YELLOW);
}

AVIAO CriaAviao(){
    AVIAO a;

        a.posicao.x = LARGURA_MAPA/2 - LARGURA_SPRITE/2;
        a.posicao.y = ALTURA_MAPA - ALTURA_SPRITE - 150;
        a.velocidade = VEL_AVIAO;
        a.centralizado = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\plane.png");
        a.curvaEsquerda = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\left-plane.png");
        a.curvaDireita = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\right-plane.png");
        a.explosao = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\explosao.png");
        a.ativo = true;

return a;
}

INIMIGO criaInimigo(char elemento, int posX, int posY){
   INIMIGO ini;
   ini.posicao.x = posX;
   ini.posicao.y = posY;
   ini.direcao = 1;

   switch(elemento){
        case 'N':
            ini.esquerda = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\left-navio.png");
            ini.direita = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\right-navio.png");
            ini.explosao = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\explosao.png");
            ini.velocidade = VEL_INI;
            ini.ativo = true;
            break;

        case 'H':
            ini.esquerda = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\left-helicoptero.png");
            ini.direita = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\right-helicoptero.png");
            ini.velocidade = VEL_INI;
            ini.ativo = true;
            break;
    }

return ini;
}

PONTE criaPonte(int posX, int posY){
PONTE ponte;

    ponte.posicao.x = posX;
    ponte.posicao.y = posY;
    ponte.textura = LoadTexture("C:\\Users\\jeehl\\OneDrive\\Desktop\\Trabalhos  2025.02\\AlgProg\\Trabalho Final\\Imagens\\ponte.png");
    ponte.ativo = true;

return ponte;
}

//----------------//

void ColisaoTiroInimigo(JOGADOR *j, TIRO *t, char *mapa[ALTURA_MAPA][LARGURA_MAPA]){

    if(t->ativo){
        int centroX = t->posicao.x + LARG_TIRO/2;
        int coordX = centroX / 40;
        int coordY = t->posicao.y / 40;

        if(coordY>=0){

            switch(*mapa[coordY][coordX]){
                case 'N':
                    j->pontuacao += 30;
                    t->ativo = false;
                    *mapa[coordY][coordX] = ' ';
                    break;
                case 'H':
                    j->pontuacao += 60;
                    t->ativo = false;
                    *mapa[coordY][coordX] = ' ';
                    break;
                case 'P':
                    j->pontuacao += 200;
                    t->ativo = false;
                    *mapa[coordY][coordX] = ' ';
                    break;
            }
        }
    }
}

void carregarFase(int fase, char mapa[TAM_LINHA][TAM_COL]) {
    char linha[256];
    FILE *arq = NULL;

    switch(fase){
        case 1: arq = fopen("fase1.txt", "r"); break;
        case 2: arq = fopen("fase2.txt", "r"); break;
        case 3: arq = fopen("fase3.txt", "r"); break;
        case 4: arq = fopen("fase4.txt", "r"); break;
        case 5: arq = fopen("fase5.txt", "r"); break;
    }

    if (!arq) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }

    for (int i = 0; i < TAM_LINHA; i++) {

        if (!fgets(linha, sizeof(linha), arq)) {
            // se acabar o arquivo, preencher resto com espaço
            memset(mapa[i], ' ', TAM_COL);
            continue;
        }

        // remove o \n
        linha[strlen(linha)-1] = '\0';

        // copia a linha para o mapa
        int n = strlen(linha);

        // copia só até onde existe texto
        for (int j = 0; j < TAM_COL; j++) {
            mapa[i][j] = (j < n) ? linha[j] : ' ';
        }
    }

    fclose(arq);
}

void carregarInimigos (char mapa[TAM_LINHA][TAM_COL], INIMIGO navio[], INIMIGO helic[], int *totalNavios, int *totalHelic)
{
        for (int i=0; i < TAM_LINHA; i++)
        {
            for (int j=0; j < TAM_COL; j++)
            {
                if (mapa[i][j] == 'N')
                {
                    navio[*totalNavios] = criaInimigo('N', j*TAM, i*TAM);
                    (*totalNavios)++;
                }
                if (mapa[i][j] == 'H')
                {
                    helic[*totalHelic] = criaInimigo('H', j*TAM, i*TAM);
                    (*totalHelic)++;
                }
            }
        }
}

void atualizaPosicaoInimigos(char mapa[TAM_LINHA][TAM_COL], INIMIGO *ini){
int i, j;

    if (ini->ativo)
    {
        Rectangle colisao = {ini->posicao.x, ini->posicao.y, TAM, TAM};

        for (int i=0; i < TAM_LINHA; i++)
        {
            for (int j=0; j < TAM_COL; j++)
            {
                if (mapa[i][j] == 'T')
                {
                    Rectangle bloco = {j*TAM, i*TAM, TAM, TAM };

                    if (CheckCollisionRecs(colisao, bloco))
                    {
                        ini->direcao *= -1; // rebater
                        ini->velocidade *= -1;
                    }
                }
            }
        }

        ini->posicao.x += ini->velocidade;

        if (ini->direcao == 1)
            DrawTexture(ini->direita, ini->posicao.x, ini->posicao.y, WHITE);
        else
            DrawTexture(ini->esquerda, ini->posicao.x, ini->posicao.y, WHITE);
    }

}

void desenhaMapa(char mapa[TAM_LINHA][TAM_COL])
{

    for (int i=0; i < TAM_LINHA; i++)
    {
        for (int j = 0; j < TAM_COL; j++)
        {
            if (mapa[i][j] == 'T')
            {
                Rectangle bloco = {j*TAM, i*TAM, TAM, TAM};
                DrawRectangle(j*TAM, i*TAM, TAM, TAM, DARKGREEN);
            }
        }
    }

}

void testeColisao(char mapa[TAM_LINHA][TAM_COL], Rectangle aviao_colisao, int *morreu, float *tempo_colisao){



}


#endif
