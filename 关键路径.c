#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
#define MAX 0x7fffffff
typedef char VertexType;
typedef int  EdgeType;

typedef struct 
{
    VertexType vertex[MAXSIZE];
    EdgeType arc[MAXSIZE][MAXSIZE];
    int vertex_num;
    int edge_num;
}Mat_Graph;

typedef struct EdgeNode
{
    int edge_vex;
    int weight;
    struct EdgeNode *next;
}EdgeNode;

typedef struct VertexNode
{
    int in;
    int data;
    EdgeNode *head;
}VextexNode;

typedef VextexNode Adj_List[MAXSIZE];//adj 邻接  

typedef struct 
{
    Adj_List adj_List;//邻接表头节点数组，根据这个可以通过指针得到后面的
    int vertex_num;//定点的数量
    int edge_num;//边的数量
}Adj_Graph;//完整的邻接表

typedef Adj_Graph* Adj_List_Graph; 

int top=-1;
int stack[MAXSIZE];

void push(int e)
{
    if(top>MAXSIZE-1)
    {
        printf("满了\n");
        return;
    }

    top++;
    stack[top]=e;
}

int pop()
{
    if(top==-1)
    {
        return -1;
    }
    int elem=stack[top];
    top--;
    return elem;
}
int is_empty()
{
    if(top==-1)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}
void create_graph(Mat_Graph *G)//做邻接矩阵
{
    G->vertex_num=10;
    G->edge_num=13;
    for(int i=0;i<G->vertex_num;i++)
    {
        G->vertex[i]=i;
    }
    for(int i=0;i<G->vertex_num;i++)
    {
        for(int j=0;j<G->vertex_num;j++)
        {
            G->arc[i][j]=0;
        }
    }
    G->arc[0][1]=3;
    G->arc[0][2]=4;
    G->arc[1][3]=5;
    G->arc[1][4]=6;
    G->arc[2][3]=8;
    G->arc[2][5]=7;
    G->arc[3][4]=3;
    G->arc[4][6]=9;
    G->arc[4][7]=4;
    G->arc[5][7]=6;
    G->arc[6][9]=2;
    G->arc[7][8]=5;
    G->arc[8][9]=3;
}
void creat_adj_graph(Mat_Graph G,Adj_List_Graph *ALG)
{
    EdgeNode* e;
    *ALG=(Adj_List_Graph)malloc(sizeof(Adj_Graph));
    (*ALG)->edge_num=G.edge_num;
    (*ALG)->vertex_num=G.vertex_num;
    for(int i;i<(*ALG)->vertex_num;i++)
    {
        (*ALG)->adj_List[i].in=0;
        (*ALG)->adj_List[i].data=G.vertex[i];
        (*ALG)->adj_List[i].head=NULL;

    }
    for(int i=0;i<(*ALG)->vertex_num;i++)
    {
        for(int j=0;j<(*ALG)->vertex_num;j++)
        {
            if(G.arc[i][j]!=0 && G.arc[i][j]<MAX)
            {
                e=(EdgeNode*)malloc(sizeof(EdgeNode));
                e->edge_vex=j;
                e->weight=G.arc[i][j];
                e->next=(*ALG)->adj_List[i].head;
                (*ALG)->adj_List[i].head=e;
                (*ALG)->adj_List[j].in++;
            }
        }
    }
}
void critical_path(Adj_List_Graph ALG)
{
    EdgeNode* e;
    int top=-1;
    int top2=-1;
    int stack[MAXSIZE];
    int stack2[MAXSIZE];
    int etv[MAXSIZE];
    int ltv[MAXSIZE];
    int curr;
    int k;
    for(int i=0;i<ALG->vertex_num;i++)
    {
        if(ALG->adj_List[i].in==0)
        {
            top++;
            stack[top]=i;
        }
    }
    for(int i=0;i<ALG->vertex_num;i++)
    {
        etv[i]=0;
    }
    while(top!=-1)
    {
        curr=stack[top];
        top--;
        printf("V%d->",ALG->adj_List[curr].data);

        top2++;
        stack2[top2]=curr;
        
        e=ALG->adj_List[curr].head;
        while(e!=NULL)
        {
            k=e->edge_vex;
            ALG->adj_List[k].in--;
            if(ALG->adj_List[k].in==0)
            {
                top++;
                stack[top]=k;
            }
            if(etv[curr]+e->weight>etv[k])
            {
                etv[k]=etv[curr]+e->weight;
            }
            e=e->next;
        }
    }
    printf("End\n");
    printf("etv: ");
    for(int i=0;i<ALG->vertex_num;i++)
    {
        printf("%d->",etv[i]);
    }
    printf("End\n");
    for(int i=0;i<ALG->vertex_num;i++)
    {
        ltv[i]=etv[ALG->vertex_num-1];
    }
    while(top2!=-1)
    {
        curr=stack2[top2];
        top2--;

        e=ALG->adj_List[curr].head;
        while(e!=NULL)
        {
            k=e->edge_vex;

            if(ltv[k]-e->weight<ltv[curr])
            {
                ltv[curr]=ltv[k]-e->weight;
            }
            e=e->next;
        }
    }
    printf("ltv: ");
    for(int i=0;i<ALG->vertex_num;i++)
    {
        printf("%d-> ",ltv[i]);
    }
    printf("End\n");
}