#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
#define MAX 0x7fffffff
typedef char Vertex_type;
typedef int Edge_type;
typedef struct 
{
    Vertex_type vertex[MAXSIZE];
    Edge_type edge[MAXSIZE][MAXSIZE];
    int vertex_num;
    int edge_num;
}MGraph;

int visited[MAXSIZE];
int front=0;
int rear=0;
int queue[MAXSIZE];

typedef struct
{
    int begin;
    int end;
    int weight;   
}Edge;

//图的邻接矩阵的创建
int CreatMGraph(MGraph *G)
{
    G->vertex_num=9;
    G->edge_num=15;
    G->vertex[0]='A';
    G->vertex[1]='B';
    G->vertex[2]='C';
    G->vertex[3]='D';
    G->vertex[4]='E';
    G->vertex[5]='F';
    G->vertex[6]='G';
    G->vertex[7]='H';
    G->vertex[8]='I';
    for(int i=0;i<G->vertex_num;i++)
    {
        for(int j=0;j<G->vertex_num;j++)
        {
            if (i==j)
            {
                G->edge[i][j]=0;
            }
            else
            {
                G->edge[i][j]=MAX;
            }
        }
    }
   
    G->edge[0][1]=1;
    G->edge[0][5]=1;

    G->edge[1][2]=1;
    G->edge[1][6]=1;
    G->edge[1][8]=1;

    G->edge[2][3]=1;
    G->edge[2][8]=1;

    G->edge[3][4]=1;
    G->edge[3][6]=1;
    G->edge[3][7]=1;
    G->edge[3][8]=1;

    G->edge[4][5]=1;
    G->edge[4][7]=1;

    G->edge[5][6]=1;

    G->edge[6][7]=1;
    for(int i=0;i<G->vertex_num;i++)
    {
        for(int j=0;j<G->vertex_num;j++)
        {
            G->edge[j][i]=G->edge[i][j];
        }
    }
    return 1;
}
int find(int *parent,int f)//查找是否是形成回路
{
    while(parent[f]>0)
    {
        f=parent[f];
    }
    return f;
}
void swap(Edge *edges,int i,int j)
{
    int temp;
    temp=edges[i].begin;
    edges[i].begin=edges[j].begin;
    edges[j].begin=temp;

    temp=edges[i].end;
    edges[i].end=edges[j].end;
    edges[j].end=temp;

    temp=edges[i].weight;
    edges[i].weight=edges[j].weight;
    edges[j].weight=temp;
    /*
    Edge temp;
    temp=edges[i];
    edges[i]=edeges[j];
    edges[j]=temp;
    */
}
void sortEdge(Edge edges[],int edge_num)
{
    for(int i=0;i<edge_num;i++)
    {
        for(int j=i+1;j<edge_num;j++)
        {
            if(edges[i].weight<edges[j].weight)
            {
                swap(edges,i,j);
            }
        }
    }
}
void MiniSpanTree_kruskal(MGraph G)
{
    int parent[MAXSIZE];//判断是否形成回路
    int i,n,m;
    int k=0;
    Edge edges[MAXSIZE];//记录一条边的begin end weight
    //Edge *edges;
    for(i=0;i<G.edge_num;i++)
    {
        for(int j=i+1;j<G.edge_num;j++)
        {
            if(G.edge[i][j]<MAX)
            {
                edges[k].begin=i;
                edges[k].end=j;
                edges[k].weight=G.edge[i][j];
                k++;
            }
        }
    }
    sortEdge(edges,G.edge_num);
    for(i=0;i<G.edge_num;i++)
    {
        parent[i]=0;
    }
    for(i=0;i<G.edge_num;i++)
    {
        n=find(parent,edges[i].begin);
        m=find(parent,edges[i].end);
        if(n!=m)
        {
            printf("(%c,%c)",G.vertex[edges[i].begin],G.vertex[i]);
        }
    }
}
int mian()
{
    return 0;
}