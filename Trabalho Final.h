#ifndef TrabalhoFinal_H
#define TrabalhoFinal_H

#include "raylib.h"
#include <stdio.h>
#include <string.h>

//--------------------------------------------
// CONSTANTES


//CONSTANTES PARA JOGADOR
#define MAXNOMEJOGADOR 10
#define MAXNOMEARQUIVO 20
#define MAXJOGADORES 10

//OUTRAS
#define OPCOES 4
#define LARGURA_MAPA 800
#define ALTURA_MAPA 960
#define TAM_LINHA 24
#define TAM_COL 20
#define TAM 40
#define MAXINIM 10
#define VEL_INI 5
#define VEL_SCROLL 5

//CONSTANTES PARA AVIÃO
#define LARGURA_SPRITE 40
#define ALTURA_SPRITE 40
#define VEL_AVIAO -2.5

//CONSTANTES PARA TIROS
#define LARG_TIRO 5
#define COMPR_TIRO 10
#define MAXTIROS 45
#define VEL_TIRO -40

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
    int combustivel;
    int vidas;
    bool ativo;
}AVIAO;

//--------------------------------------------
// PROTÓTIPOS:

int menu();

void novoJogo();

void cabecalhoPontuacao();

void salvaJogo();

JOGADOR criaJogador();

void carregarJogo();

void imprimeRanking(RANKING r);

TIRO CriarTiro(Vector2 origem);

void DispararTiro(TIRO tiros[], Vector2 origem);

void AtualizarTiro(JOGADOR *jogador, INIMIGO navios[], INIMIGO helic[], PONTE pontes[], int *totalN, int *totalH, int *totalP, TIRO *tiro, Camera2D camera);

void DesenhaTiro(TIRO tiro);

void ColisaoTiroInimigo(JOGADOR *j, INIMIGO navios[], INIMIGO helic[], PONTE pontes[], int *totalN, int *totalH, int *totalP, TIRO *t);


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
                DrawText(nomeJogo, 800/2-MeasureText(nomeJogo,60)/2, 200, 60, YELLOW);
                DrawText(inicioJogo, 550/2-MeasureText(nomeJogo,30)/2, 300, 30, YELLOW);

                // Opcoes:
                DrawText(novoJogo, 200, 450, 40, YELLOW);
                DrawText(carregaJogo, 200, 550, 40, YELLOW);
                DrawText(rankingJogo, 200, 650, 40, YELLOW);
                DrawText(sairJogo, 200, 750, 40, YELLOW);

                //  Onde esta o "quadradinho" de selecao
                posicaoY = 450 + opcaoSelecionada * 100;            // opcaoSelecionada eh a posicao de cada opcao no eixo Y (200, 300, 400...)
                DrawRectangle(150, posicaoY+10, 20, 20, YELLOW);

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
                                        DrawText(novoJogo, 200, 450, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                                case 1:
                                    // carregar jogo
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(carregaJogo, 200, 550, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                                case 2:
                                    // ranking
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(rankingJogo, 200, 650, 40, PINK);
                                        EndDrawing();
                                        estado = 1;
                                    break;
                                case 3:
                                    // sair
                                        SetTargetFPS(10);
                                        BeginDrawing();
                                        DrawText(sairJogo, 200, 750, 40, PINK);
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

void AtualizarTiro(JOGADOR *jogador, INIMIGO navios[], INIMIGO helic[], PONTE pontes[], int *totalN, int *totalH, int *totalP, TIRO *tiro, Camera2D camera) {

    if (tiro->ativo){
        tiro->posicao.y += tiro->velocidade;
        ColisaoTiroInimigo(jogador, navios, helic, pontes, totalN, totalH, totalP, tiro);

        if (tiro->posicao.y < camera.target.y - ALTURA_MAPA/2)
            tiro->ativo = false;
    }
}

void ColisaoTiroInimigo(JOGADOR *j, INIMIGO navios[], INIMIGO helic[], PONTE pontes[], int *totalN, int *totalH, int *totalP, TIRO *t)
{
    Rectangle tiros = {t->posicao.x, t->posicao.y, TAM, TAM};

        // TESTA COLISÃO TIRO-NAVIOS
        for(int i=0; i<*totalN; i++)
        {
            Rectangle n = {navios[i].posicao.x, navios[i].posicao.y, TAM, TAM};

            if (CheckCollisionRecs(tiros, n))
            {
                j->pontuacao += 30;
                t->ativo = false;
                navios[i].ativo = false;
                for(int j = i; j < *totalN; j++){
                        navios[j] = navios[j+1];
                }

                *totalN--;
                return;
            }
        }

        // TESTA COLISÃO TIRO-HELICÓPTEROS
        for(int i=0; i<*totalH; i++)
        {
            Rectangle h = {helic[i].posicao.x, helic[i].posicao.y, TAM, TAM};

            if (CheckCollisionRecs(tiros, h))
            {
                j->pontuacao += 60;
                t->ativo = false;
                helic[i].ativo = false;
                for(int j = i; j < *totalN; j++){
                    helic[j] = helic[j+1];
                }

                *totalH--;
                return;
            }
        }

        //TESTA COLISÃO TIRO-PONTES
        for(int i=0; i<*totalP; i++)
        {
            Rectangle p = {pontes[i].posicao.x, pontes[i].posicao.y, TAM, TAM};

            if (CheckCollisionRecs(tiros, p))
            {
                j->pontuacao += 200;
                t->ativo = false;
                pontes[i].ativo = false;
                for(int j = i; j < *totalP; j++){
                    pontes[j] = pontes[j+1];
                }

                *totalP--;
                return;
            }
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
        a.posicao.y = 0;
        a.velocidade = VEL_AVIAO;
        a.centralizado = LoadTexture("Imagens\\plane.png");
        a.curvaEsquerda = LoadTexture("Imagens\\left-plane.png");
        a.curvaDireita = LoadTexture("Imagens\\right-plane.png");
        a.explosao = LoadTexture("Imagens\\explosao.png");
        a.combustivel = 100;
        a.ativo = true;
        a.vidas = 3;

return a;
}

INIMIGO criaInimigo(char elemento, int posX, int posY){
   INIMIGO ini;
   ini.posicao.x = posX;
   ini.posicao.y = posY;
   ini.direcao = 1;

   switch(elemento){
        case 'N':
            ini.esquerda = LoadTexture("Imagens\\left-navio.png");
            ini.direita = LoadTexture("Imagens\\right-navio.png");
            ini.explosao = LoadTexture("Imagens\\explosao.png");
            ini.velocidade = VEL_INI;
            ini.ativo = true;
            break;

        case 'H':
            ini.esquerda = LoadTexture("Imagens\\left-helicoptero.png");
            ini.direita = LoadTexture("Imagens\\right-helicoptero.png");
            ini.velocidade = VEL_INI;
            ini.ativo = true;
            break;
    }

return ini;
}

PONTE criaPonte(int posX, int posY, int *p){
PONTE ponte;

    ponte.posicao.x = posX;
    ponte.posicao.y = posY;
    ponte.textura = LoadTexture("Imagens\\ponte.png");
    ponte.ativo = true;
    (*p)++;

return ponte;
}

//----------------//



void carregarFase(int fase, char mapa[TAM_LINHA][TAM_COL]) {
    char linha[256];
    FILE *arq = NULL;
    AVIAO a;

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
                    mapa[i][j] = ' ';
                    (*totalNavios)++;
                }
                if (mapa[i][j] == 'H')
                {
                    helic[*totalHelic] = criaInimigo('H', j*TAM, i*TAM);
                    mapa[i][j] = ' ';
                    (*totalHelic)++;
                }
            }
        }
}

void atualizaPosicaoInimigos(char mapa[TAM_LINHA][TAM_COL], INIMIGO *ini){
int i, j;
float escalaX, escalaY;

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

       if (ini->direcao == 1) {
            escalaX = (float)TAM / ini->direita.width;
            escalaY = (float)TAM / ini->direita.height;
            DrawTextureEx(ini->direita, ini->posicao, 0, escalaX, WHITE);
        } else {
            escalaX = (float)TAM / ini->esquerda.width;
            escalaY = (float)TAM / ini->esquerda.height;
            DrawTextureEx(ini->esquerda, ini->posicao, 0, escalaX, WHITE);
        }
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

void moveAviao (AVIAO *aviao, Texture2D *aviaoPosicaoAtual, bool *morreu)
{
    if (!(*morreu))
    {
        // aviao->posicao.y += VEL_AVIAO;               // -= para o aviao ir para cima

            if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))                // se o jogador clicar na seta para esquerda ou em 'a', o avião vira para a esquerda
            {
                *aviaoPosicaoAtual = aviao->curvaEsquerda;
                    aviao->posicao.x -= 10;                                                                      // e se movimenta pelo eixo x
            } else
                if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))           // se o jogador clicar na seta para direita ou em 'd', o avião vira para a direita
                {
                    *aviaoPosicaoAtual = aviao->curvaDireita;
                    aviao->posicao.x += 10;                                                                      // e se movimenta pelo eixo x
                } else                                              // senão, não vira para nenhum dos lados
                    *aviaoPosicaoAtual = aviao->centralizado;
    }
}

int encontraLinhaCamera (char mapa[TAM_LINHA][TAM_COL])
{
    bool achouLinha;

        for (int i=0; i < TAM_LINHA; i++)
        {
            achouLinha = false;
            for (int j=0; j < TAM_COL; j++)
            {
                if (mapa[i][j] == 'T')
                    achouLinha = true;
            }
            if (achouLinha)
                return i;
        }

    return -1;
}

void ColisaoTerraAviao (AVIAO *aviao, Rectangle aviao_colisao, char mapa[TAM_LINHA][TAM_COL], Texture2D *atualizaPosicao_aviao, bool *morreu, float *tempo_colisao)
{
    for (int i=0; i < TAM_LINHA; i++)
    {
        for (int j=0; j < TAM_COL; j++)
        {
            if (mapa[i][j] == 'T')
            {
                Rectangle terra_colisao = {j*TAM, i*TAM, TAM, TAM};

                    if (!(*morreu) && CheckCollisionRecs(aviao_colisao, terra_colisao))
                    {
                        *atualizaPosicao_aviao = aviao->explosao;
                        *morreu = true;
                        *tempo_colisao = GetTime();
                        aviao->vidas--;

                    }

            }
        }
    }
}

void ColisaoInimigosAviao (AVIAO *aviao, Rectangle aviao_colisao, INIMIGO navios[], INIMIGO helic[], int n, int h, Texture2D *atualizaPosicao_aviao, bool *morreu, float *tempo_colisao)
{
    for (int i=0; i < n; i++)
    {
        if (navios[i].ativo)
        {
            Rectangle navio_colisao = {navios[i].posicao.x, navios[i].posicao.y, TAM, TAM};

                if (!(*morreu) && CheckCollisionRecs(aviao_colisao, navio_colisao))
                {
                    *atualizaPosicao_aviao = aviao->explosao;
                    *morreu = true;
                    *tempo_colisao = GetTime();
                    navios[i].ativo = 0;
                    aviao->vidas--;

                }
        }
    }

    for (int i=0; i < h; i++)
    {
        if (helic[i].ativo)
        {
            Rectangle helic_colisao = {helic[i].posicao.x, helic[i].posicao.y, TAM, TAM};

                if (!(*morreu) && CheckCollisionRecs(aviao_colisao, helic_colisao))
                {
                    *atualizaPosicao_aviao = aviao->explosao;
                    *morreu = true;
                    *tempo_colisao = GetTime();
                    helic[i].ativo = 0;
                    aviao->vidas--;

                }
        }
    }
}

void resetaAviao(AVIAO *aviao, Texture2D *atualizaPosicao_aviao, bool *morreu, float *tempo_colisao)
{
    if (*morreu && aviao->vidas > 0 && (GetTime()- *tempo_colisao > 0.5))
    {
        aviao->posicao.x = (LARGURA_MAPA/2) - (LARGURA_SPRITE/2);
        aviao->posicao.y = ALTURA_MAPA - ALTURA_SPRITE - 150;
        *atualizaPosicao_aviao = aviao->centralizado;
        *morreu = false;
    }
}

void resetaInimigos(INIMIGO navio[], INIMIGO helic[], int *n, int *h)
{
    *n = 0;
    *h = 0;

        for (int i=0; i < MAXINIM; i++)
        {
            navio[i].ativo = false;
            helic[i].ativo = false;
        }
}

void postoGasolina(char mapa[TAM_LINHA][TAM_COL], Texture2D postoGas, AVIAO *aviao, bool *morreu)
{

    if (aviao->combustivel < 0)
        *morreu = true;

    for (int i = 0; i < TAM_LINHA; i++)
    {
        for (int j = 0; j < TAM_COL; j++)
        {

            if (mapa[i][j] == 'G')
            {

                if (j == 0 || mapa[i][j - 1] != 'G')
                {
                    DrawTextureEx(postoGas,(Vector2){j*TAM, i*TAM}, 0, (float)TAM/postoGas.width, WHITE);
                }


                Rectangle aviao_colisao = {aviao->posicao.x, aviao->posicao.y, LARGURA_SPRITE, ALTURA_SPRITE};
                Rectangle posto_colisao = {j*TAM, i*TAM, TAM, TAM};

                if (CheckCollisionRecs(aviao_colisao, posto_colisao)) {
                    aviao->combustivel += 30;
                    if (aviao->combustivel > 100)
                        aviao->combustivel = 100;
                }
            }
        }
    }
}

void telaGameOver(JOGADOR jogador)
{
    BeginDrawing();
    ClearBackground(BLACK);
    char textoPontuacao[100];

    DrawText("Fim de jogo", LARGURA_MAPA/2 - MeasureText("Fim de jogo", 60)/2, ALTURA_MAPA/2 - 100, 60, YELLOW);

    sprintf(textoPontuacao, "Sua pontuacao: %d", jogador.pontuacao);
    DrawText(textoPontuacao, LARGURA_MAPA/2 - MeasureText(textoPontuacao, 40)/2, ALTURA_MAPA/2, 40, WHITE);

    DrawText("Pressione ESC para sair", LARGURA_MAPA/2 - MeasureText("Pressione ESC para sair", 30)/2, ALTURA_MAPA/2 + 100, 30, YELLOW);

    EndDrawing();

    while (!WindowShouldClose() && !IsKeyPressed(KEY_ESCAPE)) {
            if(IsKeyPressed(KEY_ESCAPE))
                break;

    }
}

bool confirmaSair(void)
{
    bool saidaSolicitada = false;

        if (IsKeyPressed(KEY_ESCAPE))
            saidaSolicitada = true;

        if(saidaSolicitada)
        {
            if (IsKeyPressed(KEY_S))
                return true;
            if (IsKeyPressed(KEY_N))
                saidaSolicitada = false;
        }
    return false;
}

#endif
