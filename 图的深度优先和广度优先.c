#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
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
            G->edge[i][j]=0;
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
//深度优先的遍历
void dfs(MGraph G,int i)
{
    visited[i]=1;
    printf("%c ",G.vertex[i]);
    for(int j=0;j<G.vertex_num;j++)
    {
        if(G.edge[i][j]==1 && visited[j]==0)
        {
            dfs(G,j);
        }
    }
}
//广度优先的遍历
void bfs(MGraph G)
{
    int i=0;
    visited[i]=1;
    printf("%c ",G.vertex[i]);
    queue[rear]=i;
    rear++;
    while(front!=rear)
    {
        i=queue[front];//出错过
        front++;
        for(int j=0;j<G.vertex_num;j++)
        {
            if(G.edge[i][j]==1 && visited[j]==0)
            {
                visited[j]=1;
                printf("%c ",G.vertex[j]);
                queue[rear]=j;
                rear++;
            }
        }
    }
}
int main()
{
    MGraph G;
    CreatMGraph(&G);
    visited[MAXSIZE]=0;
    dfs(G,0);
    printf("\n");
    bfs(G);
}
/*
深度优先
1.首先确定第一个visited的值
2.然后输出出来
进入循环
判断if
符合条件的进行递归将j传入执行1，2
*/
/*
广度优先
通过类似队列来便利
首先就确定第一个visited的值
然后输出
并将其入队
进入循环
先出队一个元素

*/