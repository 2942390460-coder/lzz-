#include<stdio.h>
#include<stdlib.h>

typedef int ELemtype;

typedef struct stack
{
    ELemtype data;
    struct stack* next;
}stackNode;

int Empty(stackNode*L)
{
    return (L->next==NULL);
}

stackNode* initstack()
{
    stackNode* L=(stackNode*)malloc(sizeof(stackNode));
    L->data=-1;
    L->next=NULL;
    return L;
}


stackNode* push(stackNode* L,ELemtype e)
{
    stackNode* p=(stackNode*)malloc(sizeof(stackNode)); 
    p->next=L->next;
    p->data=e;
    L->next=p;
    return L;
}

ELemtype pop(stackNode *L)
{
    if(Empty(L))
    {
        printf("栈为空\n");
        return 0;
    }
    ELemtype i;
    stackNode *p;
    p=L->next;
    i=p->data;
    L->next=L->next->next;
    free(p);
    return i;
}

ELemtype gettop(stackNode*L)
{
    if(Empty(L))
    {
        printf("栈为空\n");
        return 0;
    }
    return L->next->data;
}

void destoryStack(stackNode* L)
{
    stackNode *p;
    while(L->next!=NULL)
    {
        p=L->next;
        L->next=L->next->next;
        free(p);
    }
    return;
}


