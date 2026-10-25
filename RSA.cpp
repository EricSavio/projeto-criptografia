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
void sugerirExpoente(int totient, int quantidade);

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
    int totiente = (p - 1) * (q - 1);
    
    cout << endl << "Informe o expoente desejado.";

    cout << endl << "Gostaria de sugestões de expoentes? (S/N)" << endl;
    char resposta;
    int quantidade = 15;
    cin >> resposta;
    if(resposta == 'S' || resposta=='s')
    {
        cout << "Gostaria de quantas sugestões? (mín: 2 / máx: 50)" << endl;
        cin >> quantidade;
        if(quantidade < 2 || quantidade > 50)
        {
            while(quantidade < 2 || quantidade > 50)
            {
                system("clear");
                cout << "Gostaria de quantas sugestões? (mín: 2 / máx: 50)" << endl;
                cin >> quantidade;
            }
        }
        cout << endl << "Aqui estão " << quantidade << " sugestões de expoentes: ";
        sugerirExpoente(totiente, quantidade);
    } else if (resposta != 'N' && resposta != 'n')
    {
        while(resposta != 'N' && resposta != 'n')
        {
            if(resposta == 'S' || resposta == 's')
            {
                int quantidade;
                cout << "Gostaria de quantas sugestões? (mín: 2 / máx: 50)" << endl;
                cin >> quantidade;
                cout << endl << "Aqui estão " << quantidade << " sugestões de expoentes: ";
                sugerirExpoente(totiente, quantidade);
                break;
            }
            system("clear");
            cout << endl << "Os valores aceitos são: S para confirmar e N para negar." << endl;
            cout << endl << "Gostaria de sugestões de expoentes? (S/N)" << endl;
            cin >> resposta;
        } 
    }
    

    int expoente;
    cout << "Seu expoente: ";
    cin >> expoente;

    cout << endl;


    while (MDC(expoente, totiente) != 1)
    {
        system("clear");
        cout << "O expoente deve ser relativamente primo ao produto de cada primo menos um." << endl;
        
        if(resposta == 'S')
        {
            cout << endl << "Aqui estão " << quantidade << " sugestões de expoentes: ";
            sugerirExpoente(totiente, quantidade);
        }

        cout << "Seu expoente: ";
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

void sugerirExpoente(int totient, int quantidade) 
{
    int expoente = 2;

    cout << "(";
    for(int i = 1; i <= quantidade; i++)
    {
        while(MDC(expoente, totient) != 1)
        {
            expoente+=1;
        }
        printf("%d", expoente);
        expoente+=1;
        if (i != quantidade)
        {
            cout << ", ";
        } else 
        {
            cout << ")";
        }
    }
    cout << endl;
}