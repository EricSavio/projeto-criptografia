#include <iostream>
#include <fstream>
#include <utility>
#include <cmath>
#include <string>

using namespace std;

void makePublicKey(int n, int e);
int MDC(int a, int b);
int isPrime(int numero);
void gerarChave();
void menuInicial();

int main()
{
    menuInicial();

    return 0;
}

void menuInicial()
{
    double opcao = 0;

    while (opcao != 4)
    {
        system("clear");
        cout << "\\\\\\\\\\\\\\\\\\\\ CRIPTOGRAFIA RSA //////////" << endl << endl;
        cout << "ESCOLHA ENTRE AS 3 OPÇÕES A SEGUIR" << endl << endl;
        cout << "1. Gerar chave pública" << endl;
        cout << "2. Encriptar" << endl;
        cout << "3. Descriptografar" << endl;
        cout << "4. Encerrar" << endl << endl;

        cout << "Opcão escolhida: ";

        cin >> opcao;

        if(opcao == 1)
        {
            gerarChave();
        }
        else if(opcao == 2)
        {
            //encriptar();
        }
        else if(opcao == 3)
        {
            //descriptografar();
        }
    }
}

void makePublicKey(int n, int e)
{
    ofstream chavepublica("chavepublica.txt");
    if(chavepublica.is_open())
    {
        chavepublica << "n: " << n << endl;
        chavepublica << "e: " << e << endl;
        chavepublica.close();
    }
}

void gerarChave()
{
    system("clear");
    
    cout << "////////// GERAR CHAVE \\\\\\\\\\\\\\\\\\\\" << endl << endl;

    int p = 0;
    int q = 0;

    while (!(isPrime(p)))
    {
        cout << "Digite o primeiro número primo: ";
        cin >> p;

        if (!(isPrime(p)))
            cout << "O número digitado não é primo." << endl << endl;
    }

    while (!(isPrime(q)))
    {
        cout << "Digite o segundo número primo: ";
        cin >> q;

        if (!(isPrime(q)))
            cout << "O número digitado não é primo." << endl << endl;
    }

    cout << endl << "Informe o expoente desejado: ";

    int expoente;
    cin >> expoente;

    cout << endl;

    int totiente = (p - 1) * (q - 1);

    while (MDC(expoente, totiente) != 1)
    {
        cout << "O expoente deve ser relativamente primo ao produto de cada primo menos um." << endl;
        
        cout << "Informe o expoente desejado: ";
        cin >> expoente;

        cout << endl;
    }

    int n = p * q;

    makePublicKey(n, expoente);

    return;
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