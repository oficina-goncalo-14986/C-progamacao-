#include <stdio.h>
#include <iostream>
using namespace std;

// JOGO 4 EM LINHA //

int col;
const int LINHAS  = 6;
const int COLUNAS = 9;

void preencheTabuleiro(string arr[LINHAS][COLUNAS]);
void mostraTabuleiro(string arr[LINHAS][COLUNAS]);
int pedePecaJogador();
bool colocaPecaTabuleiro(string peca, int coluna, string arr[LINHAS][COLUNAS]);
bool tabuleiroCheio(string arr[LINHAS][COLUNAS]);
bool ganhouJogo(int &quemGanhou, string arr[LINHAS][COLUNAS]);


int main() {
    string tabuleiro[LINHAS][COLUNAS];
    int quemJoga=1; // 1-X -1º jogar // 2-O -2ºjogar !
    int quemGanhou=0;
    int colunaJogar = 0;
    bool jogou = false;

    preencheTabuleiro(tabuleiro);
    tabuleiro[0][1] = "s";

    do {
        mostraTabuleiro(tabuleiro);
        colunaJogar = pedePecaJogador();
        jogou = colocaPecaTabuleiro("X", colunaJogar, tabuleiro);
    } while (!ganhouJogo(quemGanhou, tabuleiro) && !tabuleiroCheio(tabuleiro));

    /*tabuleiro[0][1] = "s";
    mostraTabuleiro(tabuleiro);
    mostraTabuleiro(tabuleiro);*/

    return 0;

}


void preencheTabuleiro(string arr[LINHAS][COLUNAS]) {

    for(int i = 0; i < LINHAS; i++){
        for(int j = 0; j < COLUNAS; j++){
            arr[i][j] = " ";
        }
    }
}

void mostraTabuleiro(string arr[LINHAS][COLUNAS]) {



    cout << "\n**** 4 Em Linha ****\n";
    for(int i = LINHAS - 1 ; i >= 0; i--){
        cout << "|";
        for(int j = 0; j < COLUNAS; j++){
             cout << arr[i][j] << "|";
        }
        cout << "\n";
    }

    cout << "|";
        for(int j = 0; j < COLUNAS; j++){
             cout << "-" << "|";
        }

        cout << "\n" << "|";
        for(int j = 0; j < COLUNAS; j++){
             cout <<  j << "|";
        }

    /*cout << "\nLinha 1: Coluna 2: -"  << arr[0][1] << "-";
    arr[0][1] = "a";*/

}


int pedePecaJogador() {

    // Pedir onde querer jogar
    //int col;

    cout << "\nEm que coluna queres jogar(Entre 1 e 9): ";
    cin  >> col;



    return 0;
}


bool colocaPecaTabuleiro(string peca, int coluna, string arr[LINHAS][COLUNAS]) {

   // verificar se da para colocar a peca no devido lugar que o utilizador deseja







    return false;
}


bool tabuleiroCheio(string arr[LINHAS][COLUNAS]) {
    // Verificar se o tabuleiro esta cheio , se estiver acaba o jogo



    return false;
}

bool ganhouJogo(int &quemGanhou, string arr[LINHAS][COLUNAS]) {
    // Verificar se alguem ganhou o jogo e se alguem ganhou terminar o jogo




    return false;
}
