


#include <iostream>
#include <list>

using namespace std;

int main() {

     list<int> numeros;
     int numero;
     int resultado = 1;
    

     cout << "Diz me um numero: ";
     cin  >> numero;
      
     
     for (int i = 1; i <= numero; i++){
               numeros.push_back(i);
     }
          
     for (int num : numeros){
          resultado *= num;
     }
     

     if (numero == 0) {
          resultado = 0; 
     }
        
    cout << "Multiplicacao de todos os numeros de 0 a " << numero << " é = " << resultado  << endl;
   
    return 0;
}