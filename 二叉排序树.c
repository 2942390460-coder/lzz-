#include<stdio.h>
#include<stdlib.h>
typedef struct BiTNode{
    int data;
    struct BiTNode *lchild,*rchild;
}BiTNode,*BiTree;

int a[]={};
int index=0;
void created(BiTree *p)
{
    int ch;
    ch=a[index++];
    if(a[0]==-1)
    {
        *p=NULL;
    }
    else
    {
        *p=(BiTree)malloc(sizeof(BiTNode));
        (*p)->data=ch;
        created(&(*p)->lchild);
        created(&(*p)->rchild);
    }
}

int searchBST(BiTree T,int key)
{
    if(!T)
    {
        return 0;
    }
    else if(key==T->data)
    {
        return 1;
    }
    else if(key<T->data)
    {
        return searchBST(T->lchild,key);
    }
    else
    {
        return searchBST(T->rchild,key);
    }
}
int insert(BiTree *T,int key)
{
    if(searchBST(*T,key))
    {
        return 0;
    }
    else if((*T)==NULL)
    {
        *T=(BiTree)malloc(sizeof(BiTNode));
        (*T)->lchild=NULL;
        (*T)->rchild=NULL;
        (*T)->data=key;
    }
    else if((*T)->data>key)
    {
        return insert(&(*T)->lchild,key);
    }
    else
    {
        return insert(&(*T)->rchild,key);
    }
}
int delete(BiTree *p)
{
    BiTree q,s;
    if((*p)->rchild==NULL)
    {
        q=*p;
        *p=(*p)->lchild;
        free(q);
    }
    else if ((*p)->lchild=NULL)
    {
        q=*p;
        *p=(*p)->rchild;
        free(q);
    }
    else
    {
        q=*p;
        s=(*p)->lchild;
        while(s->rchild)
        {
            q=s;
            s=s->rchild;
        }
        (*p)->data=s->data;
        if(q==(*p))
        {
            q->rchild=s->lchild;
        }
        else
        {
            q->lchild=s->lchild;
        }
        free(s);
    }
    return 1;
}
int  deleteBST(BiTree *T,int e)
{
    if(!searchBST(*T,e))
    {
        return 0;
    }
    else
    {
        if ((*T)->data==e)
        {
            return delete(T);
        }
        else if((*T)->data<e)
        {
            return deleteBST(&(*T)->lchild,e);
        }
        else
        {
            return deleteBST(&(*T)->rchild,e);
        }
    }
}