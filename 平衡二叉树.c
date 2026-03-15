#include<stdio.h>
#include<stdlib.h>

typedef struct BitNode
{
    int data;
    int bf;
    struct BitNode *lchild,*rchild;
}BitNode,*Bittree;

void R_Rotate(Bittree* T)//右旋转
{
    Bittree L;
    L=(*T)->lchild;
    (*T)->rchild=L->lchild;
    L->rchild=(*T);
    *T=L;
}

void L_Rotate(Bittree* T)
{
    
}