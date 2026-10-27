#include <iostream>
#include <fstream>
#include <utility>
#include <cmath>
#include <string>

using namespace std;

void menuInicial();
void gerarChave();
void makePublicKey(int n, int e);
void criptografar();
void funcaoCriptografia(int tamanho_frase, string frase, int n, int e);
int exponenciacaoModular(int num_caractere, int n, int e);
int MDC(int a, int b);
int isPrime(int numero);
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
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif

        cout << "\\\\\\\\\\\\\\\\\\\\ CRIPTOGRAFIA RSA //////////" << endl << endl;
        cout << "ESCOLHA ENTRE AS 3 OPÇÕES A SEGUIR" << endl << endl;
        cout << "1. Gerar chave pública" << endl;
        cout << "2. Criptografar" << endl;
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
            criptografar();
        }
        else if(opcao == 3)
        {
            //descriptografar();
        }
    }
}


int exponenciacaoModular(int num_caractere, int n, int e)
{
    int resultado = 1;

    while(e > 0)
    {
        if(e % 2 == 1)
        {
            resultado = (resultado * num_caractere) % n;
        }

        num_caractere = (num_caractere * num_caractere) % n;

        e = e / 2;
    }

    return resultado;
}


void funcaoCriptografia(int tamanho_frase, string frase, int n, int e)
{
    ofstream mensagem_criptografada("mensagem-criptografada.txt");

    if(!mensagem_criptografada.is_open())
    {
        cout << "Erro ao criar o arquivo de mensagem criptografada." << endl;
        return;
    }

    for(int i = 0; i < tamanho_frase; i++)
    {
        if(i == tamanho_frase - 1)
        {
            if(frase[i] != ' ')
            {
                mensagem_criptografada << exponenciacaoModular(frase[i] - 63, n, e);
            }
            else
            {
                mensagem_criptografada << exponenciacaoModular(28, n, e);
            }
        }

        else
        {
            if(frase[i] != ' ')
            {
                mensagem_criptografada << exponenciacaoModular(frase[i] - 63, n, e) << ' ';
            }
            else
            {
                mensagem_criptografada << exponenciacaoModular(28, n, e) << ' ';
            }
        }
    }

    mensagem_criptografada.close();
}


void criptografar()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif

    getchar();

    cout << "Digite a mensagem a ser criptografada: ";

    string frase;
    getline(cin, frase);

    cout << "Insira a chave pública: ";

    int n;
    cin >> n;

    cout << "Insira o expoente utilizado: ";

    int e;
    cin >> e;

    funcaoCriptografia(frase.length(), frase, n, e);
}


void makePublicKey(int n, int e)
{
    ofstream chave_publica("chave-publica.txt");

    if(chave_publica.is_open())
    {
        chave_publica << "n: " << n << endl;
        chave_publica << "e: " << e << endl;
        chave_publica.close();
    }
    else
    {
        cout << "Erro ao criar o arquivo da chave pública." << endl;
    }
}


void gerarChave()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif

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

        if(q == p)
        {
            cout << "Os dois números primos devem ser diferentes." << endl << endl;
            q = 0;
        }
        else if (!(isPrime(q)))
        {
            cout << "O número digitado não é primo." << endl << endl;
        }
    }

    int totiente = (p - 1) * (q - 1);

    cout << endl << "Informe o expoente desejado.";

    cout << endl << "Gostaria de sugestões de expoentes? (S/N)" << endl;

    char resposta;
    cin >> resposta;

    int quantidade = 0;

    if(resposta == 'S' || resposta == 's')
    {
        cout << "Gostaria de quantas sugestões? (mín: 2 / máx: 50)" << endl;
        cin >> quantidade;

        if(quantidade < 2 || quantidade > 50)
        {
            while(quantidade < 2 || quantidade > 50)
            {
#ifdef _WIN32
                system("cls");
#else
                system("clear");
#endif

                cout << "Gostaria de quantas sugestões? (mín: 2 / máx: 50)" << endl;
                cin >> quantidade;
            }
        }

        cout << endl << "Aqui estão " << quantidade << " sugestões de expoentes: ";
        sugerirExpoente(totiente, quantidade);

    }
    else if (resposta != 'N' && resposta != 'n')
    {
        while(resposta != 'N' && resposta != 'n')
        {
            if(resposta == 'S' || resposta == 's')
            {
                cout << "Gostaria de quantas sugestões? (mín: 2 / máx: 50)" << endl;
                cin >> quantidade;

                cout << endl << "Aqui estão " << quantidade << " sugestões de expoentes: ";
                sugerirExpoente(totiente, quantidade);

                break;
            }

#ifdef _WIN32
            system("cls");
#else
            system("clear");
#endif

            cout << endl << "Os valores aceitos são: S para confirmar e N para negar." << endl;
            cout << endl << "Gostaria de sugestões de expoentes? (S/N)" << endl;

            cin >> resposta;
        } 
    }

    int expoente;

    cout << "Seu expoente: ";
    cin >> expoente;

    cout << endl;

    while (MDC(expoente, totiente) != 1 || expoente <= 1 || expoente >= totiente)
    {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif

        cout << "O expoente deve ser maior que 1, menor que o totiente e relativamente primo ao totiente." << endl;

        if(resposta == 'S' || resposta == 's')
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
        while(MDC(expoente, totient) != 1 && expoente < totient)
        {
            expoente += 1;
        }

        if(expoente >= totient)
        {
            break;
        }

        cout << expoente;

        expoente += 1;

        if (i != quantidade)
        {
            cout << ", ";
        }
        else 
        {
            cout << ")";
        }
    }

    cout << endl;
}