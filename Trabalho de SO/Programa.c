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

int geraPid()
{
    static int pidd = 1;
    return pidd++;
}

void Estatisticas(Escalonador *escalonador, TPFila *Ftermino)
{
    int numProc = geraPid() - 1;
    int x = 5, y = 3;
    gotoxy(x, y++);
    printf("Numeros de Processos Criados:> %d", numProc);
    TpListaProcessos *aux;
    TPFila *temp;
    char flag = 0;
    int termino;

    int espera;
    int contbloqueado = 0;
    int somabloqueado = 0;
    int cont2 = 0;
    getch();
    ExibirCaixa(4, 2, 86, 30, "nenhum");
    for (int i = 1; i <= numProc; i++)
    {
        flag = 0;
        aux = escalonador->lista;
        while (aux != NULL)
        {
            if (aux->Processo.pid == i)
                termino = aux->saida;
            aux = aux->prox;
        }
        temp = Ftermino;
        while (temp->info->pid != i)
            temp = temp->prox;

        gotoxy(x, y++);
        printf("Tempo de execucao do processo: %d foi de -> %d.  Chegada: %d", i, termino - temp->info->tempoChegada, temp->info->tempoChegada);
        gotoxy(x, y++);
        if (temp->info->contFilhos > 0)
        {
            printf("Processo: %d teve %d filhos, e a espera devido aos filhos foi de: %d", i, temp->info->contFilhos, temp->info->tempoUltimoFilho - termino);
            y++;
        }

        if (temp->info->contFilhos > 0 && temp->info->tempoUltimoFilho - termino > 0)
        {
            somabloqueado += temp->info->conttempBloq + temp->info->tempoUltimoFilho - termino;
            flag = 1;
        }
        if (temp->info->conttempBloq > 0)
        {
            somabloqueado += temp->info->conttempBloq;
            flag = 1;
        }

        if (flag)
            contbloqueado++;

        if (temp->info->tempoNecessario > escalonador->quantum && temp->info->conttempBloq == 0 && temp->info->tempoUltimoFilho - termino <= 0)
            cont2++;
    }
    gotoxy(x, ++y);
    printf("Quantidade de bloqueados: %d e tempo medio de bloqueio: %d", contbloqueado, somabloqueado / contbloqueado);
    y++;
    gotoxy(x, y);
    printf("A quantidade de processos que ficaram entre os estados de Execucao e Pronto: %d", cont2);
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
        return 1; // Se a fila estiver vazia, o recurso estÃ¡ disponÃ­vel

    do
    {
        if (aux->info->recurso == recurso)
            return 0; // Recurso nÃ£o disponÃ­vel
        aux = aux->prox;
    } while (aux != pronto);

    return 1; // Recurso disponÃ­vel
}

void removerFilhoDoPai(TPFila **EsperaFilho, TpProcesso *filho, int tempExec)
{
    int pidFilho = filho->pid;
    TpProcesso *pai;
    pai = filho->ppid;

    TpFilhos *aux = pai->Filhos;
    if (aux->processo->pid == filho->pid)
    {
        pai->Filhos = pai->Filhos->prox;
        // free(aux); // dar free no aux depois
    }
    else
    {
        TpFilhos *ant = pai->Filhos;
        aux = aux->prox;
        while (aux != NULL && aux->processo->pid != filho->pid)
        {
            ant = aux;
            aux = aux->prox;
        }
        if (aux != NULL)
            ant->prox = aux->prox;
        // free(aux); // dar free no aux depois
    }

    if (pai->Filhos == NULL && pai->tempoRestante == 0)
    { // verificar se ele esta na fila de waiting e nÃ£o tem mais filhos
        int temp = pai->pid;
        pai->tempoUltimoFilho = tempExec;
        pai = DequeueEspera(&(*EsperaFilho));
        while (pai->pid != temp)
        {
            EnqueueEspera(&*EsperaFilho, &pai);
            pai = DequeueEspera(&(*EsperaFilho));
        }

        LimpaArea(2, 3, 49, 3);
        if (!isEmpty(*EsperaFilho))
        {
            ExibeConteudoFilaEspera(&(*EsperaFilho), 2, 3, 49, 3);
        }
        Sleep(500);

        if (pai->ppid != NULL)
        {
            removerFilhoDoPai(&(*EsperaFilho), pai, tempExec);
        }
    }
}

void CriaProcessoEscolha(TPFila **pronto, int tempExec)
{
    ExibirCaixa(27, 25, 60, 29, "null");
    int x = 28;
    int y = 26;
    gotoxy(x, y++);
    TpProcesso *novo = (TpProcesso *)malloc(sizeof(TpProcesso));
    novo->pid = geraPid();
    printf("PID do novo processo: %d", novo->pid);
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
    novo->tempoChegada = tempExec;
    novo->ppid = NULL;
    Enqueue(&(*pronto), &novo);
    ExibeConteudoFila(&*pronto, 44, 44, 112, 44);
    LimpaArea(27, 25, 60, 29);
}

int ExecutaQuantum(int quantum, TpProcesso **processo, TPFila **filaPronto, TPFila **filaTeclado, TPFila **filaDisco, TPFila **filaMouse, TPFila **filaEsperaFilho, int tempExec, Escalonador **escalonador, TPFila **termino)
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
                CriaProcessoEscolha(&*filaPronto, tempExec);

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
            TpProcesso *novoFilho = Criano('P', geraPid(), rand() % 5 + 1, tempExec);
            novoFilho->ppid = *processo;
            InserefilhonoPai(&(*processo), &novoFilho);
            (*processo)->contFilhos++;
            Enqueue(&(*filaPronto), &novoFilho);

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
                (*processo)->tempoRestante++; // NÃ£o consome tempo se for bloqueado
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
    Sleep(500);
    if ((*processo)->ppid != NULL)
        printf("PPID: %d", (*processo)->ppid->pid);

    if ((*processo)->tempoRestante == 0)
    {
        EnqueueEspera(&*termino, &*processo);
        if ((*processo)->Filhos != NULL)
        {
            (*processo)->ultimoBloqueio = tempExec;
            (*processo)->estado = 'W'; // Waiting
            EnqueueEspera(&(*filaEsperaFilho), &(*processo));
            ExibeConteudoFilaEspera(&*filaEsperaFilho, 2, 3, 49, 3);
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
                removerFilhoDoPai(&(*filaEsperaFilho), *processo, tempExec);
            }

            // delete (processo);
            processo = NULL;
        }
    }
    else if (FlagBloqueado == 1)
    {
        (*processo)->ultimoBloqueio = tempExec;
        switch ((*processo)->recurso)
        {
        case 'T':
            Enqueue(&(*filaTeclado), &(*processo));
            ExibeConteudoFila(&*filaTeclado, 2, 7, 49, 7);
            break;
        case 'D':
            Enqueue(&(*filaDisco), &(*processo));
            ExibeConteudoFila(&*filaDisco, 2, 11, 49, 11);
            break;
        case 'M':
            Enqueue(&(*filaMouse), &(*processo));
            ExibeConteudoFila(&*filaMouse, 2, 15, 49, 15);
            break;
        }
        // printf("Processo %d movido para fila de recurso %c\n", (*processo)->pid, (*processo)->recurso);
    }
    else
    {
        LimpaArea(44, 44, 112, 44);
        // printf("Processo %d retornando para fila de prontos.\n", (*processo)->pid);
        (*processo)->estado = 'P';
        Enqueue(&(*filaPronto), processo);
        ExibeConteudoFila(&*filaPronto, 44, 44, 112, 44);
    }
    Sleep(500);
    return i;
}

int main()
{
    srand(time(NULL));
    rand() % 10;
    TPFila *filaPronto;
    TPFila *filaTeclado, *filaDisco, *filaMouse, *filaEsperaFilho, *filaTermino;
    initFila(&filaPronto);
    initFila(&filaTeclado);
    initFila(&filaDisco);
    initFila(&filaTermino);
    initFila(&filaMouse);
    initFila(&filaEsperaFilho);
    Escalonador *escalonador;
    MaximizarConsole();
    ExibirTitulo();
    InitEscalonador(&escalonador, 5);
    TpProcesso *processo1 = Criano('P', geraPid(), rand() % 5 + 1, 0);
    TpProcesso *processo2 = Criano('P', geraPid(), rand() % 5 + 1, 0);
    TpProcesso *processo3 = Criano('P', geraPid(), rand() % 5 + 1, 0);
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

    // Enqueue(&filaPronto, &processo4);

    int tempoFatia;

    ExibeConteudoFila(&filaPronto, 44, 44, 112, 44);
    int tempoAtual = 0;
    while (!isEmpty(filaPronto) || !isEmpty(filaTeclado) || !isEmpty(filaDisco) || !isEmpty(filaMouse) || !isEmpty(filaEsperaFilho))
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
        Sleep(1000);
        if (!isEmpty(filaPronto))
        {
            TpProcesso *processoAtual = Dequeue(&filaPronto);

            if (!isEmpty(filaPronto))
            {
                ExibeConteudoFila(&filaPronto, 44, 44, 112, 44);
            }
            Sleep(500);
            // printf("saiu do if ou do loop\n ");
            int inicioExecucao = tempoAtual;
            tempoFatia = ExecutaQuantum(escalonador->quantum, &processoAtual, &filaPronto, &filaTeclado, &filaDisco, &filaMouse, &filaEsperaFilho, tempoExec, &escalonador, &filaTermino);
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
                processoLiberado->conttempBloq += tempoAtual - processoLiberado->ultimoBloqueio;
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
                processoLiberado->conttempBloq += tempoAtual - processoLiberado->ultimoBloqueio;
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
                processoLiberado->conttempBloq += tempoAtual - processoLiberado->ultimoBloqueio;
                processoLiberado->estado = 'P';
                Enqueue(&filaPronto, &processoLiberado);
            }
        }
        Sleep(500);
    }

    LimpaArea(44, 44, 112, 44);
    int xi = 44, yi = 20;
    gotoxy(xi, yi);
    printf("Aperte [ENTER] para gerar as Estatisticas");
    getch();
    system("cls");
    Estatisticas(escalonador, filaTermino);
    gotoxy(50, 20);
    gotoxy(5, 32);
    printf("Aperte [ENTER] para mostrar o diagrama de Gannt");
    getch();

    xi = 88,
    yi = 1;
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