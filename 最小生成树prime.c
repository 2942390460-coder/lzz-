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
void prim1(MGraph *G)
{
    int min;
    int i,j,k;
    int weight[MAXSIZE];
    int vex_index[MAXSIZE];
    weight[0]=0;
    vex_index[0]=0;
    for (i=1;i<G->vertex_num;i++)
    {
        weight[i]=G->edge[0][i];
        vex_index[i]=0;
    }
    for(i=0;i<G->vertex_num;i++)
    {
        min=MAX;
        j=0;
        k=0;
        while(j<G->vertex_num)
        {
            if(weight!=0 && weight[j]<min)
            {
                min=weight[j];
                k=j;
            }
            j++;
        }
        //printf("(%d,%d)\n",vex_index[k],k);
        printf("(%d,%d)",G->vertex[vex_index[k]],G->vertex[k]);
        weight[k]=0;

        for(j=0;j<G->vertex_num;j++)
        {
            if(weight!=0 && G->edge[k][j]<weight[j])
            {
                weight[j]=G->edge[k][j];
                vex_index[j]=k;
            }
        }
    }
    
}
void prim(MGraph *G)
{
    int i,j,k;
    int min;
    int weight[MAXSIZE];//候选边
    int vex_index[MAXSIZE];//值表示出发点，下表表示到达点
    //先从定点a开始
    weight[0]=0;//vex_index某点与下表相对应的权重
    vex_index[0]=0;

    for(i=1;i<G->vertex_num;i++)
    {
        weight[i]=G->edge[0][i];
        vex_index[i]=0;
    }
    for(int i=1;i<G->vertex_num;i++)
    {
        min=MAX;
        j=0;
        k=0;
        //找到最小的与之连接
        while (j<G->vertex_num)
        {
            if(weight[j]!=0 && weight[j]<min)
            {
                min=weight[j];
                k=j;
            }
            j++;
        }
    }    
    printf("(%d,%d)\n",vex_index[k],k);
    printf("(%c,%c)\n",G->vertex[vex_index[k]],G->vertex[k]);
    weight[k]=0;
    //咋后新的连接点的待选路径
    for(j=0;j<G->vertex_num;j++)
    {
        //与新节点可连接的边去做比较，有比weight小的就替换
        if(weight[j]!=0 && G->edge[k][j]<weight[j])
        {
            weight[j]=G->edge[k][j];
            vex_index[j]=k;
        }
    }
}
int main()
{
    return 0;
}