#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

typedef struct Termo
{
    float coeficiente;
    int expoente;
    struct Termo *prox;
} Termo;

void imprimirRodape()
{
    printf("\n=======================================================\n");
    printf("Trabalho de ED1 - Prof: Max\n");
    printf("UERJ - 2026\n");
    printf("Alunos: Caio Feliphe, Caíque Nunes, Gabriel Antônio,\n");
    printf("        Gustavo Guedes, Gustavo Puga e Juliana Tenório.\n");
    printf("=======================================================\n");
}

Termo *criarTermo(float coeficiente, int expoente)
{
    Termo *p = (Termo *)malloc(sizeof(Termo));
    if (p != NULL)
    {
        p->coeficiente = coeficiente;
        p->expoente = expoente;
        p->prox = NULL;
        return p;
    }
    else
    {
        printf("Nao foi possivel alocar memoria\n");
        return NULL;
    }
}

Termo *inserirTermo(Termo *listagem, float c, int e)
{
    if (listagem == NULL)
        return criarTermo(c, e);
    if (listagem->expoente == e)
    {
        listagem->coeficiente += c;
        return listagem;
    }
    if (e > listagem->expoente)
    {
        Termo *novo = criarTermo(c, e);
        novo->prox = listagem;
        return novo;
    }
    listagem->prox = inserirTermo(listagem->prox, c, e);
    return listagem;
}

Termo *somarPolinomios(Termo *p1, Termo *p2)
{
    Termo *pSoma = NULL;
    while (p1 != NULL)
    {
        pSoma = inserirTermo(pSoma, p1->coeficiente, p1->expoente);
        p1 = p1->prox;
    }
    while (p2 != NULL)
    {
        pSoma = inserirTermo(pSoma, p2->coeficiente, p2->expoente);
        p2 = p2->prox;
    }
    return pSoma;
}

Termo *multiplicarPolinomios(Termo *polinomio1, Termo *polinomio2)
{
    Termo *p = NULL;
    for (Termo *p1 = polinomio1; p1 != NULL; p1 = p1->prox)
    {
        for (Termo *p2 = polinomio2; p2 != NULL; p2 = p2->prox)
        {
            p = inserirTermo(p, p1->coeficiente * p2->coeficiente, p1->expoente + p2->expoente);
        }
    }
    return p;
}

double avaliacaoPolinomio(Termo *p, int x)
{
    if (p == NULL)
    {
        return 0;
    }
    return (double)p->coeficiente * pow(x, p->expoente) + avaliacaoPolinomio(p->prox, x);
}

void liberarPolinomio(Termo *termo)
{
    if (termo == NULL)
        return;
    liberarPolinomio(termo->prox);
    free(termo);
}

int exibirPolinomio(Termo *termo)
{
    if (termo == NULL)
    {
        printf("0\n");
        return 0;
    }

    printf("%.2fx^%d", termo->coeficiente, termo->expoente);

    if (termo->prox == NULL)
    {
        printf("\n");
        return 1;
    }

    if (termo->prox->coeficiente < 0)
    {
        printf(" ");
    }
    else
    {
        printf(" + ");
    }

    return exibirPolinomio(termo->prox);
}

Termo *lerPolinomioDoUsuario(int id)
{
    Termo *p = NULL;
    int qtd, e;
    float c;

    printf("\n--- Lendo Polinomio %d ---\n", id);
    printf("Quantos termos deseja inserir? ");
    if (scanf("%d", &qtd) != 1)
    {
        while (getchar() != '\n')
            ;
        return NULL;
    }

    for (int i = 1; i <= qtd; i++)
    {
        printf("Termo %d - Coeficiente: ", i);
        scanf("%f", &c);
        printf("Termo %d - Expoente: ", i);
        scanf("%d", &e);

        p = inserirTermo(p, c, e);
        printf("Estado atual: ");
        exibirPolinomio(p);
    }
    return p;
}

Termo *menuSoma(Termo *p1, Termo *p2)
{
    printf("\n--- SOMA ---");
    Termo *res = somarPolinomios(p1, p2);
    printf("\nResultado: ");
    exibirPolinomio(res);
    system("pause");
    return res;
}

Termo *menuMult(Termo *p1, Termo *p2)
{
    printf("\n--- MULTIPLICACAO ---");
    Termo *res = multiplicarPolinomios(p1, p2);
    printf("\nResultado: ");
    exibirPolinomio(res);
    system("pause");
    return res;
}

void menuAvaliacao(Termo *p1, Termo *p2, Termo *pRes)
{
    int x, op;
    printf("\n--- AVALIACAO ---");
    printf("\nQual polinomio avaliar?");
    printf("\n1 - Polinomio 1");
    printf("\n2 - Polinomio 2");
    printf("\n3 - Resultado da ultima operacao (Soma/Mult)");
    printf("\nEscolha: ");
    scanf("%d", &op);

    Termo *alvo = NULL;
    if (op == 1)
        alvo = p1;
    else if (op == 2)
        alvo = p2;
    else if (op == 3)
        alvo = pRes;

    if (alvo == NULL)
    {
        printf("\n[ERRO] Polinomio vazio ou nenhuma operacao realizada ainda!\n");
    }
    else
    {
        printf("Digite o valor de X: ");
        scanf("%d", &x);
        double resValue = avaliacaoPolinomio(alvo, x);
        printf("Para x = %d, P(%d) = %.2f\n", x, x, resValue);
    }
    system("pause");
}

int main()
{
    setlocale(LC_ALL, "Portuguese");
    int escolha;
    Termo *p1 = NULL, *p2 = NULL, *pRes = NULL;

    while (1)
    {
        system("cls");
        if (p1 == NULL && p2 == NULL)
        {
            printf("\n");
            printf("-----------------------------\n");
            printf(" CALCULADORA DE POLINOMIOS:   \n");
            printf("-----------------------------\n");
            printf("1 - Escrever polinomios\n");
            printf("2 - Sair\n");
            printf("-----------------------------\n");
            printf("Escolha: ");
            if (scanf("%d", &escolha) != 1)
            {
                while (getchar() != '\n')
                    ;
                continue;
            }

            if (escolha == 1)
            {
                p1 = lerPolinomioDoUsuario(1);
                p2 = lerPolinomioDoUsuario(2);
            }
            else if (escolha == 2)
            {
                imprimirRodape();
                exit(0);
            }
        }
        else
        {
            printf("=== OPERACOES DISPONIVEIS ===\n");
            printf("P1: ");
            exibirPolinomio(p1);
            printf("P2: ");
            exibirPolinomio(p2);
            if (pRes != NULL)
            {
                printf("ULTIMO RESULTADO: ");
                exibirPolinomio(pRes);
            }
            printf("-----------------------------\n");
            printf("1 - Somar (P1 + P2)\n");
            printf("2 - Multiplicar (P1 * P2)\n");
            printf("3 - Avaliar (P1, P2 ou Resultado)\n");
            printf("4 - Reescrever polinomios base\n");
            printf("5 - Sair\n");
            printf("-----------------------------\n");
            printf("Escolha: ");
            scanf("%d", &escolha);

            switch (escolha)
            {
            case 1:
                if (pRes != NULL)
                    liberarPolinomio(pRes);
                pRes = menuSoma(p1, p2);
                break;
            case 2:
                if (pRes != NULL)
                    liberarPolinomio(pRes);
                pRes = menuMult(p1, p2);
                break;
            case 3:
                menuAvaliacao(p1, p2, pRes);
                break;
            case 4:
                liberarPolinomio(p1);
                liberarPolinomio(p2);
                liberarPolinomio(pRes);
                p1 = NULL;
                p2 = NULL;
                pRes = NULL;
                break;
            case 5:
                liberarPolinomio(p1);
                liberarPolinomio(p2);
                liberarPolinomio(pRes);
                imprimirRodape();
                exit(0);
            default:
                printf("Opcao invalida!\n");
                system("pause");
            }
        }
    }
    return 0;
}