#include <iostream>
#include <fstream>
#include <utility>
#include <cmath>
#include <string>

using namespace std;

void makepublickey(int prim, int sec, int exp)
{
    int n = prim * sec;
    ofstream chavepublica("../chavepublica.txt");
    if(chavepublica.is_open())
    {
        chavepublica << n << endl;
        chavepublica << exp << endl;
        chavepublica.close();
    }
    cout << n <<  endl;
}
int MDC(int a, int b)
{
    while(b != 0)
    {
        int resto = a % b;
        a = b;
        b = resto;
    }

    return a;
}
int isPrime(int numero)
{
    if(numero <= 1)
    {
        return 0;
    }
    
    int i = 2;

    while(i <= sqrt(numero))
    {
        if(numero % i == 0)
        {
            return 0;
        }

        i++;
    }

    return 1;
}
void gerarchave(){

    system("clear");
    
    cout << "------GERAR CHAVE------" << endl << endl;
    int p = 0;
    int q = 0;
    while(!(isPrime(p)))
    {
    cout << "DIGITE O PRIMEIRO NUMERO PRIMO: " ;
    cin >> p;
    if(!(isPrime(p)))
        cout << "O NUMERO DIGITADO NAO EH PRIMO" << endl << endl;
    }
    while(!(isPrime(q)))
    {
        cout << "DIGITE O SEGUNDO NUMERO PRIMO: ";
        cin >> q;
        if(!(isPrime(q)))
            cout << "O NUMERO DIGITADO NAO EH PRIMO" << endl << endl;
    }
    int totiente = (p - 1) * (q - 1);

    cout << "INFORME O EXPOENTE DESEJADO: ";

    int expoente; cin >> expoente;

    cout << endl;


    while(MDC(expoente, totiente) != 1)
    {
        cout  << "O EXPOENTE DEVE SER RELATIVAMENTE PRIMO AO PRODUTO DE CADA PRIMO MENOS UM" << endl << endl;
        cout << "INFORME O EXPOENTE DESEJADO: ";
        cin >> expoente;
        cout << endl;
    }

    makepublickey(p, q, expoente);

    return;
}

void menuInicial()
{
    system("clear");
    cout << "-------------RSA-------------" << endl << endl;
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
            gerarchave();
            menuInicial();
        }
        else if(opcao == 2)
        {
            //encriptar();
            menuInicial();
        }
        else if(opcao == 3)
        {
            //descriptografar();
            menuInicial();
        }
        else
        {
            menuInicial();
        }
    }
}

int main()
{
    menuInicial();

    return 0;
}


