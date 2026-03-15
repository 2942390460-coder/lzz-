#include<stdio.h>
#include<stdlib.h>

typedef int Elemtype;
typedef struct Node
{
    Elemtype data;
    struct Node* next;
}Node;

Node* initList()
{
    Node* L=(Node*)malloc(sizeof(Node));
    L->data=-1;
    L->next=NULL;
    return L;
}

Node* findList(Node* L,int i)
{
    int n=0;
    while(L!=NULL && n!=i+1)
    {
        L=L->next;
        n++;   
    }
    return L;
}
void insertList(Node* L,int i,Elemtype e)
{
    if(i==1)
    {
        Node* p=(Node*)malloc(sizeof(Node));//头插法
        p->data=e;
        p->next=L->next;
        L->next=p;
    }
    else
    {
        Node* p=(Node*)malloc(sizeof(Node));//尾插法
        p->data=e;
        if(!findList(L,i-1))
        {
            return;
        }
        p->next=findList(L,i-1)->next;
        findList(L,i-1)->next=p;
        return;
    }
}

void deleteList(Node* L,int i)
{
    Node *e;
    if(!findList(L,i))
        {
            return;
        }
    e=findList(L,i);
    findList(L,i-1)->next=findList(L,i)->next;
    free(e);
    return;
}