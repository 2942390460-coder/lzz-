#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

typedef int Elemtype;
typedef struct 
{
    Elemtype* data;
    int lenght;
}Sqlist;

Sqlist* initlist()
{
    Sqlist* L=(Sqlist*)malloc(sizeof(Sqlist));
    L->lenght=0;
    L->data=(Elemtype*)malloc(sizeof(Elemtype)*MAXSIZE);
    return L;
}

int appendlist(Sqlist *L,int e)
{
    if(L->lenght>=MAXSIZE)
    {
        printf("顺序表已满\n");
        return 0;
    }
    else{
        L->lenght++;
        L->data[L->lenght]=e;
        return 1;
    }
}


void deletelist(Sqlist *L,int i)
{
    if(i>L->lenght || L->lenght<0)
    {
        printf("位于%d的位置的数字不存在\n",i);
        return;
    }
    else{
        for(;i<L->lenght;i++)
        {
            L->data[i]=L->data[i+1];
        }
        L->lenght--;
        return;
    }
}


void insertlist(Sqlist *L,int i,int e)
{
    if(L->lenght==MAXSIZE || i>L->lenght)
    {
        return;
    }
    else{
        for(;i<L->lenght;i++)
        {
            L->data[i+1]=L->data[i];
        }
        L->data[i]=e;
        L->lenght++;
    }
    return;
}

void ListElem(Sqlist *L)
{
    for(int i=0;i<L->lenght;i++)
    {
        printf("%d ",L->data[i]);
    }
    return;
}
