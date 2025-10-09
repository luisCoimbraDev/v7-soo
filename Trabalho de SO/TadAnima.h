#include <stdio.h>
#include <stdlib.h>
#include <conio2.h>
#include <time.h>
#include <windows.h>
// #include "TadPro.h"

void LimpaArea(int x1, int y1, int x2, int y2)
{
    int i, j;
    for (i = y1; i <= y2; i++)
    {
        for (j = x1; j <= x2; j++)
        {
            gotoxy(j, i);
            printf(" ");
        }
    }
}
void MaximizarConsole(void) {
    keybd_event ( VK_MENU, 0x36, 0, 0 ); 
    keybd_event ( VK_RETURN, 0x1C, 0, 0 ); 
    keybd_event ( VK_RETURN, 0x1C, KEYEVENTF_KEYUP, 0 ); 
    keybd_event ( VK_MENU, 0x38, KEYEVENTF_KEYUP, 0 ); 
    system("mode con: cols=200 lines=50"); // maximiza a janela
    Sleep(500);
}

void ExibirTitulo(){
    gotoxy(60,1);
    textcolor(BROWN);
    printf("Simulador Ciclo de Vida do Processo");
    textcolor(7);
}

void exibirFila(int ci, int li, int cf, int lf, char *titulo)
{

    int i;
    textcolor(5);
    gotoxy(ci, li);
    printf("%c", 218);
    gotoxy(cf, li);
    printf("%c", 191);
    gotoxy(ci, lf);
    printf("%c", 192);
    gotoxy(cf, lf);
    printf("%c", 217);
    int aux;

    for (i = ci + 1; i < cf; i++)
    {
        gotoxy(i, li);
        printf("%c", 196);
        if (i == (ci + cf) / 2 - strlen(titulo) / 2)
        {
            aux = i;
            gotoxy(i, li - 1);
            printf("%s", titulo);
            // i += strlen(titulo) - 1;
            // for (int k = aux; k <= i; k++)
            //{
            // gotoxy(k, lf);
            //  printf("%c", 196);
            //   }
        }
        gotoxy(i, lf);
        printf("%c", 196);
    }

    for (i = li + 1; i < lf; i++)
    {
        gotoxy(ci, i);
        printf("%c", 179);
        gotoxy(cf, i);
        printf("%c", 179);
    }
    textcolor(7);
}

void ExibirCaixa(int ci,int  li,int  cf,int  lf,char *titulo){
    int i;
    textcolor(5);
    gotoxy(ci, li);
    printf("%c", 218);
    gotoxy(cf, li);
    printf("%c", 191);
    gotoxy(ci, lf);
    printf("%c", 192);
    gotoxy(cf, lf);
    printf("%c", 217);
    int aux;

    for (i = ci + 1; i < cf; i++)
    {
        gotoxy(i, li);
        printf("%c", 196);
        gotoxy(i, lf);
        printf("%c", 196);
    }

    for (i = li + 1; i < lf; i++)
    {
        gotoxy(ci, i);
        printf("%c", 179);
        gotoxy(cf, i);
        printf("%c", 179);
    }
    textcolor(7);

}
