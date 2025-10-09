#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <conio2.h>

typedef struct TpFilho TpFilhos;
typedef struct TpProcessos TpProcesso;
typedef struct TpListaProcesso TpListaProcessos;
typedef struct Escalonado Escalonador;
typedef struct TpFila TPFila;

struct TpProcessos
{
    int pid;
    int tempoNecessario;
    int tempoRestante;
    char estado;  // 'R' - Rodando, 'P' - Pronto, 'B' - Bloqueado 'W' - Waiting
    char recurso; // 'T' - Teclado, 'D' - Disco, 'M' - Mouse
    TpFilhos *Filhos;
    TpProcesso *ppid; // Ponteiro para a o pai
    int prioridade;
};

struct TpFilho
{
    TpProcesso *processo;
    TpFilhos *prox;
};

struct TpListaProcesso
{
    TpProcesso Processo;
    int entrada;
    int saida;
    TpListaProcessos *prox;
};

struct Escalonado
{
    TpListaProcessos *lista;
    int quantum;
    int processosCriados;
};

void InitEscalonador(Escalonador **escalonador, int quantum)
{
    *escalonador = (Escalonador *)malloc(sizeof(Escalonador));
    (*escalonador)->lista = NULL;
    (*escalonador)->quantum = quantum;
    (*escalonador)->processosCriados = 0;
}

void InserefilhonoPai(TpProcesso *pai, TpProcesso *filho)
{

    if (pai->Filhos == NULL)
    {
        pai->Filhos = (TpFilhos *)malloc(sizeof(TpFilhos));
        ;
        pai->Filhos->processo = filho;
        pai->Filhos->prox = NULL;
    }
    else
    {

        TpFilhos *aux = pai->Filhos;
        while (aux->prox != NULL)
        {
            aux = aux->prox;
        }
        aux->prox = (TpFilhos *)malloc(sizeof(TpFilhos));
        aux->prox->processo = filho;
        aux->prox->prox = NULL;
    }
};

TpListaProcessos *crianoLista(TpProcesso processo, int entrada, int saida)
{
    TpListaProcessos *novo = (TpListaProcessos *)malloc(sizeof(TpListaProcessos));
    novo->Processo = processo;
    novo->entrada = entrada;
    novo->saida = saida;
    novo->prox = NULL;
    return novo;
};

void inserirGantt(Escalonador **escalonador, TpProcesso *processo, int entrada, int saida)
{

    if ((*escalonador)->lista == NULL)
    {
        (*escalonador)->lista = crianoLista(*processo, entrada, saida);
    }
    else
    {
        TpListaProcessos *aux = (*escalonador)->lista;
        while (aux->prox != NULL)
        {
            aux = aux->prox;
        }

        aux->prox = crianoLista(*processo, entrada, saida);
        aux = aux->prox;
    }
};

struct TpFila
{
    TpProcesso *info;
    TPFila *prox;
};

void initFila(TPFila **fila)
{
    *fila = NULL;
};

char isEmpty(TPFila *fila)
{
    return fila == NULL;
};

TpProcesso *Criano(char Estado, int pid, int prioridade)
{ // a gnt manda o pid por que se n for assim ele gera o mesmo pid pra todo mundo, temos que tratar se ja existe um pid igual antes de chamar essa funcao
    srand(time(NULL));
    TpProcesso *novo = (TpProcesso *)malloc(sizeof(TpProcesso));
    novo->pid = pid;
    novo->tempoNecessario = rand() % 6 + 2; // de 2 a 7; // Gera um tempo necessário aleatório entre 1 e 20
    novo->tempoRestante = novo->tempoNecessario;
    novo->estado = Estado;
    novo->recurso = 'N';
    novo->Filhos = NULL;
    novo->ppid = NULL; // pid do pai, se for processo inicial, ppid = -1
    novo->prioridade = prioridade;
    return novo;
};

void Enqueue(TPFila **fila, TpProcesso **processo)
{
    TPFila *novo = (TPFila *)malloc(sizeof(TPFila));

    novo->info = *processo;
    novo->prox = NULL;

    if (isEmpty(*fila))
    {
        *fila = novo;
        novo->prox = novo;
    }
    else
    {
        if ((*fila)->info->prioridade > novo->info->prioridade)
        {
            TPFila *temp = *fila, *aux;
            aux = *fila;
            novo->prox = *fila;
            while (aux->prox != (*fila))
            {
                aux = aux->prox;
            }
            (*fila) = novo;
            aux->prox = (*fila);
        }
        else
        {
            TPFila *aux = (*fila);
            while (aux->prox != (*fila) && aux->prox->info->prioridade <= novo->info->prioridade)
            {
                aux = aux->prox;
            }
            novo->prox = aux->prox;
            aux->prox = novo;
        }
    }
};

TpProcesso *Dequeue(TPFila **fila)
{

    if (!isEmpty(*fila))
    {

        TPFila *aux = *fila;
        TPFila *temp = aux;

        if (aux->prox == *fila)
        {
            *fila = NULL;
        }
        else
        {
            TPFila *ultimo = *fila;
            while (ultimo->prox != *fila)
            {
                ultimo = ultimo->prox;
            }
            *fila = (*fila)->prox;
            ultimo->prox = *fila;
        }

        TpProcesso *info = aux->info;
        aux = NULL;
        // delete aux;

        return info;
    }
};

TpProcesso *DequeueEspera(TPFila **fila)
{
    if (!isEmpty(*fila))
    {
        TPFila *aux = *fila;
        (*fila) = (*fila)->prox;
        return aux->info;
    }
};

void EnqueueEspera(TPFila **Espera, TpProcesso **processo)
{

    TPFila *novo = (TPFila *)malloc(sizeof(TPFila));
    // printf("Entrou no enqueue");
    // getch();
    novo->info = *processo;
    novo->prox = NULL;

    if (isEmpty(*Espera))
    {
       
        (*Espera) = novo;
    }
    else
    {
        if ((*Espera)->info->prioridade > novo->info->prioridade)
        {
            novo->prox = *Espera;
            *Espera = novo;
        }
        else
        {
            TPFila *aux = (*Espera);
            while (aux->prox != NULL && aux->prox->info->prioridade <= novo->info->prioridade)
            {
                aux = aux->prox;
            }
            novo->prox = aux->prox;
            aux->prox = novo;
        }
    }
}

char PegaRecurso(TPFila *filaRecurso)
{
    TpProcesso *processo = Dequeue(&filaRecurso);
    return processo->recurso; // Recurso liberado com sucesso
};
