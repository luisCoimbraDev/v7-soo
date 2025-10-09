#include <stdio.h>
#include <stdlib.h>
#include <conio2.h>
#include <time.h>
#include <windows.h>
#include "TadPro.h"
#include "TadAnima.h"
#include <conio.h>

void ExibeConteudoFila(TPFila **fila, int ci, int li, int cf, int lf)
{
    int x, y;
    TPFila *aux1;
    LimpaArea(ci, lf, cf, lf);
    y = lf;
    x = ci;

    aux1 = *fila;
    do
    {
        gotoxy(x, y);
        printf("P%d", aux1->info->pid);
        textcolor(5);
        gotoxy(x + 4, y);
        printf("%c", 179);
        gotoxy(x + 4, y - 1);
        printf("%c", 194);
        gotoxy(x + 4, y + 1);
        printf("%c", 193);
        textcolor(7);
        x += 7;

        aux1 = aux1->prox;
    } while (aux1 != *fila);
}

void ExibeConteudoFilaEspera(TPFila **fila, int ci, int li, int cf, int lf)
{
    int x, y;
    TPFila *aux1;
    LimpaArea(ci, lf, cf, lf);
    y = lf;
    x = ci;

    aux1 = *fila;
    do
    {
        gotoxy(x, y);
        printf("P%d", aux1->info->pid);
        textcolor(5);
        gotoxy(x + 4, y);
        printf("%c", 179);
        gotoxy(x + 4, y - 1);
        printf("%c", 194);
        gotoxy(x + 4, y + 1);
        printf("%c", 193);
        textcolor(7);
        x += 7;

        aux1 = aux1->prox;
    } while (aux1 != NULL);
}

char VerificaRecurso(char recurso, TPFila *pronto)
{
    TPFila *aux = pronto;
    if (isEmpty(pronto))
        return 1; // Se a fila estiver vazia, o recurso está disponível

    do
    {
        if (aux->info->recurso == recurso)
            return 0; // Recurso não disponível
        aux = aux->prox;
    } while (aux != pronto);

    return 1; // Recurso disponível
}

void removerFilhoDoPai(TPFila **EsperaFilho, TpProcesso *filho)
{
    int pidFilho = filho->pid;
    char flagEncontrou = 0;
    TPFila *aux1;
    boolean flagsaida = FALSE;

    TpProcesso *pai;
    if (isEmpty(*EsperaFilho))
    {
        pai = filho->ppid;
    }
    else
    {

        TPFila *temp = *EsperaFilho;
        pai = DequeueEspera(&(*EsperaFilho));

        while (pai->pid != filho->ppid->pid && !flagsaida)
        {
            EnqueueEspera(&(*EsperaFilho), &pai);
            pai = DequeueEspera(&(*EsperaFilho));
            if (pai == temp->info)
                flagsaida = TRUE;
        }
    }

    if (flagsaida) // se nao achou na fila
        pai = filho->ppid;

    TpFilhos *aux = pai->Filhos;
    if (aux != NULL && aux->processo->pid == pidFilho)
    {
        pai->Filhos = aux->prox;
        aux = NULL;
    }
    else
    {
        TpFilhos *ant = pai->Filhos;
        aux = aux->prox;
        while (aux != NULL && !flagEncontrou)
        {
            if (aux->processo->pid == pidFilho)
            {
                ant->prox = aux->prox;
                flagEncontrou = 1;
            }
            else
            {
                ant = aux;
                aux = aux->prox;
            }
        }
    }

    if (pai->Filhos == NULL)
    {
        if (pai->ppid != NULL)
        {
            removerFilhoDoPai(&*EsperaFilho, pai);
        }

        LimpaArea(2, 3, 24, 3);
        if (!isEmpty(*EsperaFilho))
        {
            ExibeConteudoFilaEspera(&(*EsperaFilho), 2, 3, 24, 3);
        }
    }
    else
    {
        EnqueueEspera(&(*EsperaFilho), &pai);
        // printf("Pai %d ainda tem filhos, retornando ele para a fila de espera\n", pai->pid);
    }
}

void CriaProcessoEscolha(TPFila **pronto)
{
    int x = 27;
    int y = 6;
    gotoxy(x, y++);
    TpProcesso *novo = (TpProcesso *)malloc(sizeof(TpProcesso));
    printf("Defina o PID do processo: ");
    scanf("%d", &novo->pid);
    gotoxy(x, y++);
    printf("Defina o tempo de exec: ");
    scanf("%d", &novo->tempoNecessario);
    gotoxy(x, y++);
    printf("Digite a prioridade(0-5):>");
    scanf("%d", &novo->prioridade);
    novo->tempoRestante = novo->tempoNecessario;
    novo->estado = 'P';
    novo->recurso = 'N';
    novo->Filhos = NULL;
    novo->ppid = NULL;
    Enqueue(&(*pronto), &novo);
    ExibeConteudoFila(&*pronto, 44, 44, 112, 44);
    LimpaArea(x, 6, x + 30, y);
}

int ExecutaQuantum(int quantum, TpProcesso **processo, TPFila **filaPronto, TPFila **filaTeclado, TPFila **filaDisco, TPFila **filaMouse, TPFila **filaEsperaFilho, int tempExec, Escalonador **escalonador)
{
    int i;
    srand(time(NULL));
    char flagRecurso = -1;
    char FlagBloqueado = 0;
    int pidpai = (*processo)->pid;
    TPFila *aux1;
    int x1, y1;
    int x, y;
    int tempoRecurso = 0;
    ExibirCaixa(59, 4, 98, 15, "processo");
    LimpaArea(60, 5, 97, 14);

    if (isEmpty(*filaPronto))
        LimpaArea(44, 44, 112, 44);

    if ((*processo)->recurso != 'N')
        tempoRecurso = rand() % 5 + 1;
    Sleep(1000);
    for (i = 0; i < quantum && (*processo)->tempoRestante > 0 && !FlagBloqueado; i++, tempExec++)
    {
        gotoxy(100, 5);
        printf("Tempo Execucao: ");
        textcolor(LIGHTGREEN);
        printf("%d", tempExec);
        textcolor(RED);
        gotoxy(100, 6);
        printf("QUANTUM: %d", quantum);
        textcolor(7);
        if (kbhit())
        {
            char op = toupper(_getch());

            switch (op)
            {
            case 'N':
                CriaProcessoEscolha(&*filaPronto);
                (*escalonador)->processosCriados += 1;
                break;
            }
        }

        x1 = 66;
        y1 = 5;
        gotoxy(x1, y1++);
        printf("Pid: %d,", (*processo)->pid);
        gotoxy(x1, y1++);
        printf("Tempo Restante: ");
        textcolor(LIGHTGREEN);
        printf("%d ", (*processo)->tempoRestante);
        textcolor(7);
        gotoxy(x1, y1++);
        printf("Recurso Utilizado: %c", (*processo)->recurso);
        gotoxy(x1, y1++);
        printf("Prioridade: %d", (*processo)->prioridade);
        gotoxy(x1, y1++);
        if ((*processo)->ppid != NULL)
            printf("PPID: %d", (*processo)->ppid->pid);

        if (rand() % 20 < 3)
        { // 20% de chance de criar um filho
            // printf("criando processo filho\n");
            TpProcesso *novoFilho = Criano('P', pidpai * i + rand() % 50, rand() % 5 + 1);
            novoFilho->ppid = *processo;
            InserefilhonoPai(*processo, novoFilho);
            Enqueue(&(*filaPronto), &novoFilho);
            (*escalonador)->processosCriados += 1;
            gotoxy(1, 1);
            ExibeConteudoFila(&*filaPronto, 44, 44, 112, 44);
        }
        (*processo)->tempoRestante--;
        if (rand() % 10 < 8 && tempoRecurso == 0)
        { // 30% de chance de pedir recurso
            // rintf("Processo %d solicitando recurso...\n", (*processo)->pid);

            flagRecurso = rand() % 3;
            switch (flagRecurso)
            {
            case 0:
                (*processo)->recurso = 'T'; // Teclado
                break;
            case 1:
                (*processo)->recurso = 'D'; // Disco
                break;
            case 2:
                (*processo)->recurso = 'M'; // Mouse
                break;
            }
            tempoRecurso = rand() % 5 + 1;
            // printf("Processo %d solicitou recurso %c\n", (*processo)->pid, (*processo)->recurso);
            if (!VerificaRecurso((*processo)->recurso, *filaPronto))
            {
                (*processo)->estado = 'B';    // Bloqueado
                (*processo)->tempoRestante++; // Não consome tempo se for bloqueado
                FlagBloqueado = 1;            // Indica que o processo foi bloqueado
                // printf("Processo %d bloqueado por recurso %c\n", (*processo)->pid, (*processo)->recurso);
            }
        }

        if (tempoRecurso != 0)
            tempoRecurso--;
        // if (!FlagBloqueado)
        // printf("Executando processo %d, Tempo Restante: %d\n", (*processo)->pid, (*processo)->tempoRestante);

        Sleep(1000);
    }
    gotoxy(100, 5);
    printf("Tempo Execucao: ");
    textcolor(LIGHTGREEN);
    printf("%d", tempExec);
    textcolor(7);

    x1 = 66;
    y1 = 5;
    gotoxy(x1, y1++);
    printf("Pid: %d", (*processo)->pid);
    gotoxy(x1, y1++);
    printf("Tempo Restante: ");
    textcolor(LIGHTGREEN);
    printf("%d", (*processo)->tempoRestante);
    textcolor(7);
    gotoxy(x1, y1++);
    printf("Recurso Utilizado: %c", (*processo)->recurso);
    gotoxy(x1, y1++);
    printf("Prioridade: %d", (*processo)->prioridade);
    gotoxy(x1, y1++);
    if ((*processo)->ppid != NULL)
        printf("PPID: %d", (*processo)->ppid->pid);

    if ((*processo)->tempoRestante == 0)
    {
        if ((*processo)->Filhos != NULL)
        {
            (*processo)->estado = 'W'; // Waiting
            EnqueueEspera(&(*filaEsperaFilho), &(*processo));
            ExibeConteudoFilaEspera(&*filaEsperaFilho, 2, 3, 24, 3);
            // printf("\nProcesso: %d colocado em wait devido ter filhos rodando\n", (*processo)->pid);
        }
        else
        {
            // printf("Processo %d finalizado.\n", (*processo)->pid);
            (*processo)->estado = 'F'; // Finalizado
            // printf("checkando se tem pai para remover do pai\n");
            if ((*processo)->ppid != NULL)
            {
                // printf("Esse processo tem pai, vamos tentar remover ele do pai\n");
                removerFilhoDoPai(&(*filaEsperaFilho), *processo);
            }

            // delete (processo);
            processo = NULL;
        }
    }
    else if (FlagBloqueado == 1)
    {
        switch ((*processo)->recurso)
        {
        case 'T':
            Enqueue(&(*filaTeclado), &(*processo));
            ExibeConteudoFila(&*filaTeclado, 2, 7, 24, 7);
            break;
        case 'D':
            Enqueue(&(*filaDisco), &(*processo));
            ExibeConteudoFila(&*filaDisco, 2, 11, 24, 11);
            break;
        case 'M':
            Enqueue(&(*filaMouse), &(*processo));
            ExibeConteudoFila(&*filaMouse, 2, 15, 24, 15);
            break;
        }
        // printf("Processo %d movido para fila de recurso %c\n", (*processo)->pid, (*processo)->recurso);
    }
    else
    {
        getch();
        LimpaArea(44, 44, 112, 44);
        // printf("Processo %d retornando para fila de prontos.\n", (*processo)->pid);
        (*processo)->estado = 'P';
        Enqueue(&(*filaPronto), processo);
        ExibeConteudoFila(&*filaPronto, 44, 44, 112, 44);
    }
    return i;
}

int main()
{
    srand(time(NULL));
    rand() % 10;
    TPFila *filaPronto;
    TPFila *filaTeclado, *filaDisco, *filaMouse, *filaEsperaFilho;
    initFila(&filaPronto);
    initFila(&filaTeclado);
    initFila(&filaDisco);
    initFila(&filaMouse);
    initFila(&filaEsperaFilho);
    Escalonador *escalonador;
    MaximizarConsole();
    ExibirTitulo();
    // getch();
    InitEscalonador(&escalonador, 5);
    TpProcesso *processo1 = Criano('P', 1, rand() % 5 + 1);
    TpProcesso *processo2 = Criano('P', 2, rand() % 5 + 1);
    TpProcesso *processo3 = Criano('P', 3, rand() % 5 + 1);
    // TpProcesso *processo4 = Criano('P', 4);
    int tempoExec = 0;
    exibirFila(43, 43, 113, 45, "Prontos");      // largura maxima 155 coluna e 50 linhas
    exibirFila(1, 2, 50, 4, "Waiting p/ Forkk"); //(2, 3, 24, 3,)
    exibirFila(1, 6, 50, 8, "Waiting p/ Teclado");
    exibirFila(1, 10, 50, 12, "Waiting p/ Disco");
    exibirFila(1, 14, 50, 16, "Waiting p/ Mouse");
    gotoxy(50, 46);
    textcolor(LIGHTCYAN);
    printf("Aperte [N] durante a execucao para criar um novo processo");
    textcolor(7);
    Enqueue(&filaPronto, &processo1);
    Enqueue(&filaPronto, &processo2);
    Enqueue(&filaPronto, &processo3);
    escalonador->processosCriados += 3;
    // Enqueue(&filaPronto, &processo4);

    int tempoFatia;

    ExibeConteudoFila(&filaPronto, 44, 44, 112, 44);
    int tempoAtual = 0;
    while (!isEmpty(filaPronto) || !isEmpty(filaTeclado) || !isEmpty(filaDisco) || !isEmpty(filaMouse))
    {

        // LimpaArea(56, 28, 84, 28);

        if (!isEmpty(filaPronto))
        { // mostrando a fila
            ExibeConteudoFila(&filaPronto, 44, 44, 112, 44);
        }
        else
        {
            LimpaArea(44, 44, 112, 44);
        }
        getch();
        if (!isEmpty(filaPronto))
        {
            TpProcesso *processoAtual = Dequeue(&filaPronto);

            if (!isEmpty(filaPronto))
            {
                ExibeConteudoFila(&filaPronto, 44, 44, 112, 44);
            }
            // printf("saiu do if ou do loop\n ");
            int inicioExecucao = tempoAtual;
            tempoFatia = ExecutaQuantum(escalonador->quantum, &processoAtual, &filaPronto, &filaTeclado, &filaDisco, &filaMouse, &filaEsperaFilho, tempoExec, &escalonador);
            tempoExec += tempoFatia;
            int fimExecucao = tempoAtual + tempoFatia;

            inserirGantt(&escalonador, processoAtual, inicioExecucao, fimExecucao);
            tempoAtual += (fimExecucao - inicioExecucao);
        }
        else
            tempoAtual++;

        if (!isEmpty(filaTeclado))
        {
            if (VerificaRecurso('T', filaPronto))
            {
                TpProcesso *processoLiberado = Dequeue(&filaTeclado);
                LimpaArea(2, 7, 49, 7);

                if (!isEmpty(filaTeclado))
                {
                    ExibeConteudoFila(&filaTeclado, 2, 7, 49, 7);
                }

                processoLiberado->estado = 'P';
                Enqueue(&filaPronto, &processoLiberado);
            }
        }
        if (!isEmpty(filaDisco))
        {
            if (VerificaRecurso('D', filaPronto))
            {
                TpProcesso *processoLiberado = Dequeue(&filaDisco);

                LimpaArea(2, 11, 49, 11);
                if (!isEmpty(filaDisco))
                {
                    ExibeConteudoFila(&filaDisco, 2, 11, 49, 11);
                }

                processoLiberado->estado = 'P';
                Enqueue(&filaPronto, &processoLiberado);
            }
        }
        if (!isEmpty(filaMouse))
        {
            if (VerificaRecurso('M', filaPronto))
            {
                TpProcesso *processoLiberado = Dequeue(&filaMouse);

                LimpaArea(2, 15, 49, 15);
                if (!isEmpty(filaMouse))
                {
                    ExibeConteudoFila(&filaMouse, 2, 15, 49, 15);
                }
                processoLiberado->estado = 'P';
                Enqueue(&filaPronto, &processoLiberado);
            }
        }
    }

    LimpaArea(44, 44, 112, 44);
    int xi = 44, yi = 20;
    gotoxy(xi, yi);
    printf("Aperte [ENTER] para gerar as Estatisticas");
    getch();
    system("cls");
    gotoxy(50, 20);
    printf("Numeros de Processos Criados:> %d", escalonador->processosCriados);
    xi = 50,
    yi = 7;
    gotoxy(xi, yi++);
    printf("Estado atual do Gantt Chart:");
    TpListaProcessos *aux2 = escalonador->lista;

    while (aux2 != NULL)
    {
        gotoxy(xi, yi++);
        printf("Processo %d: Entrada %d, Saida %d", aux2->Processo.pid, aux2->entrada, aux2->saida);
        aux2 = aux2->prox;
    }

    getch();

    return 0;
}
