#include <iostream>
#include <fstream>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <limits>
#include <cstdlib>

using namespace std;

#define int long long

// Menu, limpa terminal, pausar tela e ler inteiros
void menuInicial();
void limpaTerminal();
void pausarTela();
int lerInteiro(const string &mensagem);

// Operações matemáticas
int MDC(int a, int b);
int isPrime(int numero);
int inversoModular(int e, int modulo);
int exponenciacaoModular(int num_caractere, int n, int e);

// Geração de chaves
void gerarChave();
void sugerirExpoente(int totient, int quantidade);
void makePublicKey(int n, int e);

// Criptografia
void criptografar();
void funcaoCriptografia(string frase, int n, int e);

// Descriptografia
void descriptografar();
void receberMensagemCriptografada(int d, int produto);
void gerarMensagemDescriptografada(vector<int> &mensagem_criptografada, int d, int produto);

// ==================== FUNÇÕES AUXILIARES =======================

signed main()
{
    menuInicial();

    return 0;
}

void menuInicial()
{
    auto opcao = 0;

    while (opcao != 4)
    {
        limpaTerminal();

        cout << "======================================" << endl;
        cout << "--------- CRIPTOGRAFIA RSA -----------" << endl;
        cout << "======================================" << endl
             << endl;

        cout << "ESCOLHA ENTRE AS 4 OPÇÕES A SEGUIR" << endl
             << endl;
        cout << "1. Gerar chave pública" << endl;
        cout << "2. Criptografar" << endl;
        cout << "3. Descriptografar" << endl;
        cout << "4. Encerrar" << endl
             << endl;

        opcao = lerInteiro("Opção escolhida: ");

        if (opcao == 1)
        {
            gerarChave();
        }
        else if (opcao == 2)
        {
            criptografar();
        }
        else if (opcao == 3)
        {
            descriptografar();
        }
    }
}

void limpaTerminal()
{
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausarTela()
{
    cout << endl << "Pressione Enter para voltar ao menu...";
    cin.get();
}

int lerInteiro(const string &mensagem)
{
    int valor;

    while (true)
    {
        cout << mensagem;

        if (cin >> valor && cin.peek() == '\n')
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }

        cout << "Entrada inválida. Digite apenas números inteiros." << endl << endl;
        cin.clear();                                          // tira o cin do estado de falha
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // descarta o resto da linha
    }
}

// ==================== OPERAÇÕES MATEMÁTICAS ====================

int MDC(int a, int b)
{
    while (b != 0)
    {
        int resto = a % b;

        a = b;
        b = resto;
    }

    return a;
}

int isPrime(int numero)
{
    if (numero <= 1)
    {
        return 0;
    }

    int i = 2;

    while (i <= sqrt(numero))
    {
        if (numero % i == 0)
        {
            return 0;
        }

        i++;
    }

    return 1;
}

int inversoModular(int e, int modulo)
{
    if (modulo == 0)
    {
        return 0;
    }
    else if (e % modulo == 0)
    {
        return 0;
    }

    int mod_original = modulo;

    vector<int> coeficientes;

    while (e % modulo != 0)
    {
        coeficientes.push_back(e / modulo);

        int resto = e % modulo;
        e = modulo;
        modulo = resto;
    }

    reverse(coeficientes.begin(), coeficientes.end());

    vector<int> fatores(1, 1);

    int tamanho = coeficientes.size();

    for (int i = 0; i < tamanho; i++)
    {
        if (i == 0)
        {
            fatores.push_back(fatores[i] * coeficientes[i]);
        }
        else
        {
            fatores.push_back((fatores[i] * coeficientes[i]) + fatores[i - 1]);
        }
    }

    if (tamanho % 2 == 0)
    {
        fatores[fatores.size() - 2] *= -1;
    }
    else
    {
        fatores[fatores.size() - 1] *= -1;
    }

    return (fatores[fatores.size() - 2] % mod_original + mod_original) % mod_original;
}

int exponenciacaoModular(int num_caractere, int n, int e)
{
    int resultado = 1;

    while (e > 0)
    {
        if (e % 2 == 1)
        {
            resultado = (resultado * num_caractere) % n;
        }

        num_caractere = (num_caractere * num_caractere) % n;

        e = e / 2;
    }

    return resultado;
}

// ==================== GERAÇÃO DE CHAVES ====================

void gerarChave()
{
    limpaTerminal();

    cout << "======================================" << endl;
    cout << "------------ GERAR CHAVE -------------" << endl;
    cout << "======================================" << endl
         << endl;

    int p = 0;
    int q = 0;

    while (!(isPrime(p)))
    {
        p = lerInteiro("Digite o primeiro número primo: ");

        if (!(isPrime(p)))
        {
            cout << "O número digitado não é primo." << endl
                 << endl;
            p = 0;
        }
        else if (p < 10)
        {
            cout << "O primo deve ser maior que 10" << endl
                 << endl;
            p = 0;
        }
    }

    while (!(isPrime(q)))
    {
        q = lerInteiro("Digite o segundo número primo: ");

        if (q == p)
        {
            cout << "Os dois números primos devem ser diferentes." << endl
                 << endl;
            q = 0;
        }
        else if (!(isPrime(q)))
        {
            cout << "O número digitado não é primo." << endl
                 << endl;
            q = 0;
        }
        else if (q < 10)
        {
            cout << "O primo deve ser maior que 10" << endl
                 << endl;
            q = 0;
        }
    }

    int totiente = (p - 1) * (q - 1);

    cout << endl
         << "Informe o expoente desejado.";

    cout << endl
         << "Gostaria de sugestões de expoentes? (S/N)" << endl;

    char resposta;
    cin >> resposta;

    int quantidade = 0;

    if (resposta == 'S' || resposta == 's')
    {
        quantidade = lerInteiro("Gostaria de quantas sugestões? (mín: 2 / máx: 50)\n");

        if (quantidade < 2 || quantidade > 50)
        {
            while (quantidade < 2 || quantidade > 50)
            {
                limpaTerminal();

                quantidade = lerInteiro("Gostaria de quantas sugestões? (mín: 2 / máx: 50)\n");
            }
        }

        cout << endl
             << "Aqui estão " << quantidade << " sugestões de expoentes: ";
        sugerirExpoente(totiente, quantidade);
    }
    else if (resposta != 'N' && resposta != 'n')
    {
        while (resposta != 'N' && resposta != 'n')
        {
            if (resposta == 'S' || resposta == 's')
            {
                quantidade = lerInteiro("Gostaria de quantas sugestões? (mín: 2 / máx: 50)\n");

                cout << endl
                     << "Aqui estão " << quantidade << " sugestões de expoentes: ";
                sugerirExpoente(totiente, quantidade);

                break;
            }

            limpaTerminal();

            cout << endl
                 << "Os valores aceitos são: S para confirmar e N para negar." << endl;
            cout << endl
                 << "Gostaria de sugestões de expoentes? (S/N)" << endl;

            cin >> resposta;
        }
    }

    int expoente;

    expoente = lerInteiro("Seu expoente: ");

    cout << endl;

    while (MDC(expoente, totiente) != 1 || expoente <= 1 || expoente >= totiente)
    {
        limpaTerminal();

        cout << "O expoente deve ser maior que 1, menor que o totiente e relativamente primo ao totiente." << endl;

        if (resposta == 'S' || resposta == 's')
        {
            cout << endl
                 << "Aqui estão " << quantidade << " sugestões de expoentes: ";
            sugerirExpoente(totiente, quantidade);
        }

        expoente = lerInteiro("Seu expoente: ");

        cout << endl;
    }

    int n = p * q;

    makePublicKey(n, expoente);
    pausarTela();

    return;
}

void sugerirExpoente(int totient, int quantidade)
{
    int expoente = 2;

    cout << "(";

    for (int i = 1; i <= quantidade; i++)
    {
        while (MDC(expoente, totient) != 1 && expoente < totient)
        {
            expoente += 1;
        }

        if (expoente >= totient)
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

void makePublicKey(int n, int e)
{
    ofstream chave_publica("chave-publica.txt");

    if (chave_publica.is_open())
    {
        chave_publica << "n: " << n << endl;
        chave_publica << "e: " << e << endl;
        chave_publica.close();
        cout << "Arquivo \"chave-publica.txt\" gerado com sucesso!" << endl;
    }
    else
    {
        cout << "Erro ao criar o arquivo da chave pública." << endl;
    }
}

// ==================== CRIPTOGRAFIA ====================

void criptografar()
{
    limpaTerminal();
    
    cout << "======================================" << endl;
    cout << "----------- CRIPTOGRAFIA -------------" << endl;
    cout << "======================================" << endl
         << endl;

    cout << "Digite a mensagem a ser criptografada: ";

    string frase;
    getline(cin, frase);

    transform(frase.begin(), frase.end(), frase.begin(), ::toupper);
    
    int n;
    n = lerInteiro("\nInsira o \"n\" da chave pública: ");

    int e;
    e = lerInteiro("Insira o expoente \"e\" utilizado: ");

    funcaoCriptografia(frase, n, e);
    pausarTela();
}

void funcaoCriptografia(string frase, int n, int e)
{
    ofstream mensagem_criptografada("mensagem-criptografada.txt");

    if (!mensagem_criptografada.is_open())
    {
        cout << "Erro ao criar o arquivo de mensagem criptografada." << endl;
        return;
    }

    int tamanho_mensagem = frase.length();

    for (int i = 0; i < tamanho_mensagem; i++)
    {
        if (i != tamanho_mensagem - 1)
        {
            if (frase[i] != ' ')
            {
                mensagem_criptografada << exponenciacaoModular(frase[i] - 63, n, e) << ' ';
            }
            else
            {
                mensagem_criptografada << exponenciacaoModular(28, n, e) << ' ';
            }
        }

        else
        {
            if (frase[i] != ' ')
            {
                mensagem_criptografada << exponenciacaoModular(frase[i] - 63, n, e);
            }
            else
            {
                mensagem_criptografada << exponenciacaoModular(28, n, e);
            }
        }
    }

    mensagem_criptografada.close();
    cout << endl << "Arquivo \"mensagem-criptografada.txt\" gerado com sucesso!" << endl;
}

// ==================== DESCRIPTOGRAFIA ====================

void descriptografar()
{
    limpaTerminal();

    cout << "======================================" << endl;
    cout << "---------- DESCRIPTOGRAFIA -----------" << endl;
    cout << "======================================" << endl
         << endl;

    cout << "Siga as instruções para descriptografar a mensagem." << endl
         << endl;
    int p;
    p = lerInteiro("Digite o p: ");

    int q;
    q = lerInteiro("Digite o q: ");

    int e;
    e = lerInteiro("Digite o e: ");


    int totient = (p - 1) * (q - 1);
    int n = p * q;

    while (MDC(e, totient) != 1)
    {
        cout << "O e deve ser relativamente primo ao multiplicação de cada primo menos 1" << endl
             << endl;
        e = lerInteiro("Digite novamente o \"e\": ");
    }

    int d = inversoModular(e, totient);

    receberMensagemCriptografada(d, n);
    pausarTela();
}

void receberMensagemCriptografada(int d, int n)
{
    string mensagem;

    cout << "Digite a mensagem criptografada: ";
    getline(cin, mensagem);

    int caractere_atual;

    vector<int> mensagem_criptografada;

    stringstream percorrer_mensagem(mensagem);
    while (percorrer_mensagem >> caractere_atual)
    {
        mensagem_criptografada.push_back(caractere_atual);
    }

    gerarMensagemDescriptografada(mensagem_criptografada, d, n);
}

void gerarMensagemDescriptografada(vector<int> &mensagem_criptografada, int d, int n)
{
    ofstream mensagem_descriptografada("mensagem-descriptografada.txt");

    if (!mensagem_descriptografada.is_open())
    {
        cout << "Erro ao criar o arquivo de mensagem descriptografada." << endl;
        return;
    }

    int caractere;

    int tamanho_mensagem_criptografada = mensagem_criptografada.size();

    for (int i = 0; i < tamanho_mensagem_criptografada; i++)
    {
        caractere = exponenciacaoModular(mensagem_criptografada[i], n, d);

        if (caractere != 28)
        {
            mensagem_descriptografada << (char)(caractere + 63);
        }
        else
        {
            mensagem_descriptografada << char(caractere + 4);
        }
    }

    mensagem_descriptografada.close();
    cout << endl << "Arquivo \"mensagem-descriptografada.txt\" gerado com sucesso!" << endl;
}