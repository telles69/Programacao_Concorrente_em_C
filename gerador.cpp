#include <iostream>
#include <fstream>

using namespace std;

int main() {
    ofstream arquivo;

    arquivo.open("ids.txt");
    if (arquivo.is_open()) {
        cout << "Criando arquivo ids.txt" << endl;

        for (int i = 1; i <= 1000000; ++i) {
            arquivo << i << "\n";
        }

        arquivo.close();
        cout << "Arquivo criado com sucesso!" << endl;
    } else {
        cout << "Erro: Nao foi possivel abrir ou criar o arquivo." << endl;
    }

    return 0;
}