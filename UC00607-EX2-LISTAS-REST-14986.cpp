/*1 - Controlar os pedidos de um restaurante .. McDonald’s, Noddy, o que quiserem
       1.a - Menu para poder controlar:
Novo Pedido
Pedido Satisfeito
Ver Lista de Pedidos
Sair/Fechar Programa


2 - A qualquer momento eu posso ter um novo pedido
       2.a - Tenho de ter um menu (min 5 pratos possiveis) .. que diz quero o Prato A ou Prato B .. é colocado na Lista

3 - A qualquer momento a ‘cozinha’ dizer ter o prato pronto
       3.a - O Chef diz que tenho o prato A ou prato B pronto .. é retirado da Lista

*/

#include <iostream>
#include <list>

using namespace std;

list<int> pedidos;

void menu_pedidos ( ) {
    
    int prato_escolhido; 
    string Prato_A = "Cheeseburger";
    string Prato_B = "Double Cheeseburger";
    string Prato_C = "Big Mac";
    string Prato_D = "Big Arch";
    string Prato_E = "CBO";

    cout << "\n======= MC MENU =========\n";
    cout << "1 - " << Prato_A << "\n";
    cout << "2 - " << Prato_B << "\n";
    cout << "3 - " << Prato_C <<"\n";
    cout << "4 - " << Prato_D << "\n";
    cout << "5 - " << Prato_E << "\n";
    cin  >> prato_escolhido;
   

    switch (prato_escolhido) {
        case 1:
            pedidos.push_front(Prato_A);
            cout << "O seu pedido entrou em espera.\n";
            break;
        case 2:
            pedidos.push_front(Prato_B);
            cout << "O seu pedido entrou em espera.\n";
            break;
        case 3:
            pedidos.push_front(Prato_C);
            cout << "O seu pedido entrou em espera.\n";
            break;
        case 4:
            pedidos.push_front(Prato_D);
            cout << "O seu pedido entrou em espera.\n";
            break;
        case 5:
            pedidos.push_back(Prato_E);
            cout << "O seu pedido entrou em espera.\n";
            break;
        default:
            cout << "Opcao Invalida\n";
            break;
    }

}

void menu_rest (){

    int opcao;
    
    cout << "Novo pedido (1): \n";
    cout << "Pedido Satisfeito (2): \n";
    cout << "Ver Lista de Pedidos (3): \n";
    cout << "Sair (0): \n";
    cin  >> opcao; 
    
    do {
        switch ( opcao ) {
            
            case 1: 
                menu_pedidos();
                break;
            case 2: 
                
                break;
            case 3: 
                cout << pedidos();
                break;
            default: 
                cout << "Opcao Invalida\n"; 
                break;
        } 

    } while (opcao == 0);

}



int main() {

     

    cout << "Seja bem vindo ao McDonald's \n\n"; 
    
    menu_rest ();


   
    return 0;
}