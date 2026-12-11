
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>
#include <vector>

using namespace std;

const int LARGURA = 60;
const int ALTURA = 22;
const int RAQUETE = 4;

const int LARGURA_TOTAL = LARGURA + 2;
const int ALTURA_TOTAL = ALTURA + 6;

int jogadorY = ALTURA / 2 - RAQUETE / 2;
int iaY = ALTURA / 2 - RAQUETE / 2;

int pontosJogador = 0;
int pontosIA = 0;

double bolaX = LARGURA / 2.0;
double bolaY = ALTURA / 2.0;

double vx = -0.75;
double vy = 0.30;

double velocidade = 0.75;


HANDLE hConsole;

vector<CHAR_INFO> buffer(
    ALTURA_TOTAL * LARGURA_TOTAL
);

// Variaveis da IA
int alvoIA = ALTURA / 2;
int erroIA = 0;
int modoIA = 0;
int contadorIA = 0;
int atrasoIA = 0;

// Desenhar caracter no buffer
void colocar(int x, int y, char c) {

    if (x < 0 || x >= LARGURA_TOTAL ||
        y < 0 || y >= ALTURA_TOTAL)
        return;

    int pos = y * LARGURA_TOTAL + x;

    buffer[pos].Char.AsciiChar = c;
    buffer[pos].Attributes = 7;
}

// Limpar buffer da memoria
void limparBuffer() {

    for (int i = 0; i < (int)buffer.size(); i++) {

        buffer[i].Char.AsciiChar = ' ';
        buffer[i].Attributes = 7;
    }
}

// Mostrar buffer na consola
void apresentar() {

    SMALL_RECT area = {
        0, 0,
        LARGURA_TOTAL - 1,
        ALTURA_TOTAL - 1
    };

    COORD tamanho = {
        LARGURA_TOTAL,
        ALTURA_TOTAL
    };

    COORD origem = {0, 0};

    WriteConsoleOutputA(
        hConsole,
        buffer.data(),
        tamanho,
        origem,
        &area
    );
}

// Desenhar jogo
void desenhar() {

    limparBuffer();
    string nome_jogador;





    string titulo = "P O N G";

    for (int i = 0; i < (int)titulo.size(); i++)
        colocar(27 + i, 0, titulo[i])
        ;
    cout << "Diga me o seu nome: ";
    cin  >> nome_jogador;


    string placar =
        nome_jogador + to_string(pontosJogador) +
        "   :   " + to_string(pontosIA) + "   IA";

    int inicio = (LARGURA_TOTAL - placar.size()) / 2;

    for (int i = 0; i < (int)placar.size(); i++)
        colocar(inicio + i, 2, placar[i]);

    string controlos = "W / S = MOVIMENTAR | ESC = SAIR";

    inicio = (LARGURA_TOTAL - controlos.size()) / 2;

    for (int i = 0; i < (int)controlos.size(); i++)
        colocar(inicio + i, 4, controlos[i]);

    // Limites do campo
    for (int x = 0; x < LARGURA_TOTAL; x++) {

        colocar(x, 5, '=');
        colocar(x, ALTURA + 5, '=');

    }

    // Campo
    for (int y = 0; y < ALTURA; y++) {

        colocar(0, y + 6, '|');
        colocar(LARGURA_TOTAL - 1, y + 6, '|');

        colocar(LARGURA_TOTAL / 2, y + 6, ':');
    }

    // Raquete jogador
    for (int i = 0; i < RAQUETE; i++)
        colocar(2, jogadorY + i + 6, '#');

    // Raquete IA
    for (int i = 0; i < RAQUETE; i++)
        colocar(LARGURA - 1, iaY + i + 6, '#');

    // Bola
    colocar(
        (int)round(bolaX) + 1,
        (int)round(bolaY) + 6,
        'O'
    );

    apresentar();
}

// Reiniciar IA
void reiniciarIA() {

    alvoIA = ALTURA / 2;

    erroIA = 0;
    modoIA = rand() % 3;

    contadorIA = 0;
    atrasoIA = 0;
}

// Reiniciar bola
void reiniciarBola(int direcao) {

    bolaX = LARGURA / 2.0;
    bolaY = ALTURA / 2.0;

    velocidade = 0.75;

    vx = velocidade * direcao;

    int aleatorio = rand() % 3 - 1;

    vy = aleatorio * 0.35;

    if (vy == 0)
        vy = 0.25;

    reiniciarIA();

    Sleep(700);
}

// Controlar jogador
void controlarJogador() {

    while (_kbhit()) {

        int tecla = _getch();

        if (tecla == 27)
            exit(0);

        if (tecla == 'w' || tecla == 'W')
            jogadorY--;

        if (tecla == 's' || tecla == 'S')
            jogadorY++;

        jogadorY = max(
            0,
            min(ALTURA - RAQUETE, jogadorY)
        );
    }
}

// IA com estrategias diferentes
void controlarIA() {

    contadorIA++;

    // A IA escolhe uma nova estrategia
    // de tempos a tempos
    if (contadorIA >= 100) {

        contadorIA = 0;

        modoIA = rand() % 3;

        erroIA = rand() % 7 - 3;

        atrasoIA = rand() % 4;
    }

    // A IA calcula onde a bola pode chegar
    if (vx > 0) {

        double tempo =
            (LARGURA - 3 - bolaX) / vx;

        double previsao = bolaY + vy * tempo;

        // Reflexao nas paredes
        while (previsao < 0 || previsao > ALTURA - 1) {

            if (previsao < 0)
                previsao = -previsao;

            if (previsao > ALTURA - 1)
                previsao = 2 * (ALTURA - 1) - previsao;
        }

        // Estrategia 0: tentar antecipar
        if (modoIA == 0) {

            alvoIA = (int)previsao + erroIA;
        }

        // Estrategia 1: seguir a bola com erro
        else if (modoIA == 1) {

            alvoIA = (int)bolaY + erroIA;
        }

        // Estrategia 2: reagir mais tarde
        else {

            if (bolaX > LARGURA / 2)
                alvoIA = (int)bolaY + erroIA;
        }

    } else {

        // Quando a bola vai para o jogador,
        // a IA tenta regressar ao centro
        if (modoIA != 2)
            alvoIA = ALTURA / 2 + erroIA;
    }

    alvoIA = max(
        0,
        min(ALTURA - RAQUETE, alvoIA - RAQUETE / 2)
    );

    // Pequenas pausas de reacao
    if (atrasoIA > 0) {

        atrasoIA--;
        return;
    }

    // Movimento gradual da raquete
    int centroIA = iaY + RAQUETE / 2;

    if (centroIA < alvoIA && iaY < ALTURA - RAQUETE)
        iaY++;

    else if (centroIA > alvoIA && iaY > 0)
        iaY--;
}

// Movimento da bola
void movimentarBola() {

    bolaX += vx;
    bolaY += vy;

    // Parede superior
    if (bolaY <= 0) {

        bolaY = 0;
        vy = fabs(vy);
    }

    // Parede inferior
    if (bolaY >= ALTURA - 1) {

        bolaY = ALTURA - 1;
        vy = -fabs(vy);
    }

    // Colisao com jogador
    if (bolaX <= 3 &&
        bolaX >= 1.5 &&
        bolaY >= jogadorY &&
        bolaY < jogadorY + RAQUETE &&
        vx < 0) {

        bolaX = 3.1;

        velocidade = min(1.25, velocidade + 0.025);

        vx = velocidade;

        double efeito =
            (bolaY - (jogadorY + RAQUETE / 2.0))
            / (RAQUETE / 2.0);

        vy = efeito * 0.65;
    }

    // Colisao com IA
    if (bolaX >= LARGURA - 4 &&
        bolaX <= LARGURA - 2 &&
        bolaY >= iaY &&
        bolaY < iaY + RAQUETE &&
        vx > 0) {

        bolaX = LARGURA - 4.1;

        velocidade = min(1.25, velocidade + 0.025);

        vx = -velocidade;

        double efeito =
            (bolaY - (iaY + RAQUETE / 2.0))
            / (RAQUETE / 2.0);

        vy = efeito * 0.65;
    }

    vy = max(-0.9, min(0.9, vy));
}

// Verificar pontos
void verificarPontos() {

    if (bolaX < 0) {

        pontosIA++;

        reiniciarBola(1);
    }

    else if (bolaX >= LARGURA) {

        pontosJogador++;

        reiniciarBola(-1);
    }
}

// Programa principal
int main() {



    srand((unsigned int)time(0));

    SetConsoleTitleA("PONG - Jogador contra IA");

    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // Esconder cursor
    CONSOLE_CURSOR_INFO info;

    info.dwSize = 1;
    info.bVisible = FALSE;

    SetConsoleCursorInfo(hConsole, &info);

    // Configurar consola
    COORD tamanho = {
        LARGURA_TOTAL,
        ALTURA_TOTAL
    };

    SetConsoleScreenBufferSize(hConsole, tamanho);

    SMALL_RECT janela = {
        0, 0,
        LARGURA_TOTAL - 1,
        ALTURA_TOTAL - 1
    };

    SetConsoleWindowInfo(hConsole, TRUE, &janela);

    SetConsoleMode(
        hConsole,
        ENABLE_PROCESSED_OUTPUT
    );

    reiniciarIA();

    desenhar();

    // Jogo infinito
    while (true) {

        controlarJogador();

        controlarIA();

        movimentarBola();

        verificarPontos();

        desenhar();

        Sleep(20);
    }

    return 0;
}
