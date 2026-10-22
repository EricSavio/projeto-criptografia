#include <iostream>
#include <fstream>
#include <utility>

using namespace std;

void menuInicial();
void gerarChave();
void encriptar();
void descriptografar();

int main()
{
    menuInicial();

    return 0;
}

void menuInicial()
{
    system("clear");
    
    cout << "ESCOLHA ENTRE AS 3 OPÇÕES A SEGUIR" << endl << endl;
    cout << "1. Gerar chave pública" << endl;
    cout << "2. Encriptar" << endl;
    cout << "3. Descriptografar" << endl;
    cout << "4. Encerrar" << endl << endl;

    double opcao; cin >> opcao;

    while (opcao != 4)
    {
        if(opcao == 1)
        {
            gerarChave();
            menuInicial();
        }
        else if(opcao == 2)
        {
            encriptar();
            menuInicial();
        }
        else if(opcao == 3)
        {
            descriptografar();
            menuInicial();
        }
        else
        {
            menuInicial();
        }
    }
}
