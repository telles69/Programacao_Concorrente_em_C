#include <iostream>
#include <cstdlib>

using namespace std;

int main() {
    cout << "P.0: Iniciando o processo P.1" << endl;

    int status = system("p1.exe");

    if (status == 0) {
        cout << "P.0: Processo P.1 finalizado com exito." << endl;
    } else {
        cerr << "P.0: Processo P.1 finalizou com erro (codigo: " << status << ")." << endl;
    }

    return 0;
}