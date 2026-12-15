/*
(X)1 - Peça ao utilizador 2 números
(X)2 - Crie uma função que receba esses números
(X)3 - Nessa função crie uma Lista onde irá guardar nessa lista todos os números entre o número 1 e o número 2
dados pelo utilizador, por ex: se o utilizador der 3 e 6, irá colocar na lista: 3, 4, 5, 6
(X)4 - Depois de colocar na lista, percorra a lista e apanhe os números intermitentes , ora sim, ora não, ou seja,
continuando o exemplo em cima, irá olhar para o 3 e 5 , não olhando para o 4 e 6, de relembrar que coloquei 3 e 6
inicialmente. Com esses números vais somar e ter uma soma de todos os números intermitentes.
(X)5 -nar a soma efetuada, e Ainda na função, irá devolver/retor na main, mostra a Soma realizada.
  Numero negativo nao estaa a dar 
*/

#include <iostream>
#include <list>

using namespace std;

int listas (int n1, int n2) {

    list<int> numeros;
    int soma = 0;
    
        
        for (int i = n1; i <= n2; i++){ 
        numeros.push_back(i);
       
            if (i <= -1 ){
                i += 1;
                soma = soma - (i - 1);
            }else {
                i += 1;
                soma = soma + (i - 1);
            }
        
       
        }
        
    

    for(int num : numeros){
        cout << num;
        cout << " ";
    }

    cout << "\nA soma dos números intermitentes é  ";
    
    return soma;
}

int main() {

    int numero1, numero2;

    cout << "Diga me um numero: ";
    cin  >> numero1;
    cout << "Diga me outro numero: ";
    cin  >> numero2;


    cout << listas(numero1, numero2) << "\n";

   
    return 0;
}