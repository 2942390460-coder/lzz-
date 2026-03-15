#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
#define MAXEDGE 200
#define MAX 0x10000
typedef char Vertex_type;
typedef int Edge_type;

typedef struct 
{
    Vertex_type vertex[MAXSIZE];
    Edge_type edge[MAXSIZE][MAXSIZE];
    int vertex_num;
    int edge_num;
}MGraph;

void creatGraph(MGraph *G)
{
    G->vertex_num=9;
    G->edge_num=16;
    for(int i=0;i<G->vertex_num;i++)
    {
        G->vertex[i]=i;
    }
    for(int i=0;i<G->vertex_num;i++)
    {
        for(int j=0;j<G->edge_num;j++)
        {
            if(i==j)
            {
                G->edge[i][i]=0;
            }
            else
            {
                G->edge[i][j]=MAXSIZE;
            }
        }
    }

    G->edge[0][1]=1;
    G->edge[0][2]=5;

    G->edge[1][2]=3;
    G->edge[1][3]=7;
    G->edge[1][4]=5;

    G->edge[2][4]=1;
    G->edge[2][5]=7;

    G->edge[3][4]=2;
    G->edge[3][6]=3;

    G->edge[4][5]=3;
    G->edge[4][6]=6;
    G->edge[4][7]=9;

    G->edge[5][7]=2;

    G->edge[6][7]=2;
    G->edge[6][8]=7;

    G->edge[7][8]=4;
    for(int i=0;i<G->edge_num;i++)
    {
        for(int j;j<G->edge_num;j++)
        {
            G->edge[j][i]=G->edge[i][j];
        }
    }
}

int choose(int distance[],int found[],int vertex_num)
{
    int min=MAX;
    int minPos;
    for(int i=0;i<vertex_num;i++)
    {
        if(distance[i]<min && found[i]==0)
        {
            min=distance[i];
            minPos=i;
        }
    }
    return minPos;
}
void dijkstra(MGraph G,int begin)
{
    int found[MAXSIZE];
    int path[MAXSIZE];
    int distance[MAXSIZE];
    for(int i=0;i<G.edge[begin][i];i++)
    {
        found[i]=0;
        path[i]=-1;
        distance[i]=G.edge[begin][i];
    }
    found[begin]=1;
    distance[begin]=0;
    int next;
    for(int i=1;i<G.vertex_num;i++)
    {
        next=choose(distance,found,G.vertex_num);
        //printf("%d",next);
        found[next]=1;
        for(int j=0;j<G.vertex_num;j++)
        {
            if(found[j]==0)
            {
                if(distance[next]+G.edge[next][j]<distance[j])
                {
                    distance[j]=distance[next]+G.edge[next][j];
                    path[j]=next;
                }
            }
        }
    }
}
int main()
{
    return 0;
}
int choose1(int distance[],int found[],int vertex_num)
{
    int min=MAX;
    int minPos;
    for(int i=0;i<vertex_num;i++)
    {
        if(distance[i]<min && found[i]==0)
        {
            min=distance[i];
            minPos=i;
        }
    }
    return minPos;
}
void dijkstra1(MGraph G,int begin)
{
    int distance[MAXSIZE];
    int found[MAXSIZE];
    int path[MAXSIZE];
    for(int i=0;i<G.vertex_num;i++)
    {
        distance[i]=G.edge[begin][i];
        found[i]=0;
        path[i]=-1;
    }
    found[begin]=1;
    distance[begin]=0;
    int next;
    for(int i=1;i<G.vertex_num;i++)
    {
        next=choose1(distance,found,G.vertex_num);
        found[next]=1;
        for(int j=0;j<G.vertex_num;j++)
        {
            if (found[j]==0)
            {
                if(G.edge[next][j]+distance[next]<distance[j])
                {
                    distance[j]=G.edge[next][j]+distance[next];
                    path[j]=next;
                }
            }
        }
    }
    for(int i=0;i<G.vertex_num;i++)
    {
        printf("v0->v%d:%d",i,distance[i]);
        int j=i;
        printf("v%d",i);
        while (path[j]!=-1)
        {
            printf("v%d",path[j]);
            j=path[j];
        }
        printf("v0\n");
    }
}
