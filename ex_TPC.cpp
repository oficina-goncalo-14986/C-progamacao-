#include <iostream>
#include <vector>
using namespace std;

int main() {

    vector<int> nums;
    int num, soma = 0, i = 0;

    do {
        cout << "Escreva um numero (0 para sair): ";
        cin >> num;

        

        if (num != 0) {
            nums.push_back(num);
            i++;
        }

    } while (num != 0);

    for (int j = 0; j < i; j++) {
        soma +=   nums[j];
    }

    cout << "O resultado da soma é =  " << soma << endl;

    return 0;
}