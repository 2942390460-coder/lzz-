#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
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
    G->vertex_num=14;
    G->edge_num=20;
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
    G->arc[0][4]=1;
    G->arc[0][5]=1;
    G->arc[0][11]=1;
    G->arc[1][2]=1;
    G->arc[1][4]=1;
    G->arc[1][8]=1;
    G->arc[2][5]=1;
    G->arc[2][6]=1;
    G->arc[2][9]=1;
    G->arc[3][2]=1;
    G->arc[3][13]=1;
    G->arc[4][7]=1;
    G->arc[5][8]=1;
    G->arc[5][12]=1;
    G->arc[6][5]=1;
    G->arc[8][7]=1;
    G->arc[9][10]=1;
    G->arc[10][13]=1;
    G->arc[12][9]=1;
}
void create_adj_graph(Mat_Graph G,Adj_List_Graph* ALG)//做邻接表，用邻接矩阵转化；
{
    EdgeNode* e;
    *ALG=(Adj_List_Graph)malloc(sizeof(Adj_Graph));
    (*ALG)->vertex_num=G.vertex_num;
    (*ALG)->edge_num=G.edge_num;
    for(int i=0;i<(*ALG)->vertex_num;i++)
    {
        (*ALG)->adj_List[i].in=0;
        (*ALG)->adj_List[i].data=G.vertex[i];
        (*ALG)->adj_List[i].head=NULL;
    }
    for(int i=0;i<G.vertex_num;i++)
    {
        for(int j=0;j<G.vertex_num;j++)
        {
            if(G.arc[i][j]==1)
            {
                e=(EdgeNode*)malloc(sizeof(EdgeNode));
                e->edge_vex=j;
                e->next=(*ALG)->adj_List[i].head;
                (*ALG)->adj_List[i].head=e;
                (*ALG)->adj_List[j].in++;
            }
        }
    }
}
void topological_sort(Adj_List_Graph ALG)
{
    EdgeNode* e;
    int curr;
    int k;

    for(int i=0;i<ALG->vertex_num;i++)
    {
        if(ALG->adj_List[i].in==0)
        {
            push(i);
        }
    }
    while(is_empty()!=0)
    {
        curr=pop();
        printf("V%d->",ALG->adj_List[curr].data);
        e=ALG->adj_List[curr].head;
        while(e!=NULL)
        {
            k=e->edge_vex;
            ALG->adj_List[k].in--;
            if(ALG->adj_List[k].in==0)
            {
                push(k);
            }
            e=e->next;
        }
    }
}
int main()
{
    Mat_Graph G;
    Adj_List_Graph ALG;
    create_graph(&G);
    create_adj_graph(G,&ALG);
    topological_sort(ALG);
    return 0;
}
/*
#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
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
    Adj_List adj_List;//邻接表头节点数组
    int vertex_num;//顶点的数量
    int edge_num;//边的数量
}Adj_Graph;//完整的邻接表

typedef Adj_Graph* Adj_List_Graph; 

int top=-1;
int stack[MAXSIZE];

//入栈操作
void push(int e)
{
    if(top >= MAXSIZE - 1)  //修正栈满判断条件
    {
        printf("栈已满\n");
        return;
    }
    top++;
    stack[top]=e;
}

//出栈操作
int pop()
{
    if(top==-1)
    {
        return -1;  //用-1表示栈空
    }
    int elem=stack[top];
    top--;
    return elem;
}

//判断栈是否为空，空返回1，非空返回0
int is_empty()
{
    return top == -1 ? 1 : 0;
}

//创建邻接矩阵
void create_graph(Mat_Graph *G)
{
    G->vertex_num=14;
    G->edge_num=20;
    for(int i=0;i<G->vertex_num;i++)
    {
        G->vertex[i]=i;  //顶点数据为0-13
    }
    //初始化邻接矩阵
    for(int i=0;i<G->vertex_num;i++)
    {
        for(int j=0;j<G->vertex_num;j++)
        {
            G->arc[i][j]=0;
        }
    }
    //设置边
    G->arc[0][4]=1;
    G->arc[0][5]=1;
    G->arc[0][11]=1;
    G->arc[1][2]=1;
    G->arc[1][4]=1;
    G->arc[1][8]=1;
    G->arc[2][5]=1;
    G->arc[2][6]=1;
    G->arc[2][9]=1;
    G->arc[3][2]=1;
    G->arc[3][13]=1;
    G->arc[4][7]=1;
    G->arc[5][8]=1;
    G->arc[5][12]=1;
    G->arc[6][5]=1;
    G->arc[8][7]=1;
    G->arc[9][10]=1;
    G->arc[10][13]=1;
    G->arc[12][9]=1;
}

//从邻接矩阵转换为邻接表
void create_adj_graph(Mat_Graph G, Adj_List_Graph* ALG)
{
    EdgeNode* e;
    *ALG = (Adj_List_Graph)malloc(sizeof(Adj_Graph));
    (*ALG)->vertex_num = G.vertex_num;
    (*ALG)->edge_num = G.edge_num;
    
    //初始化邻接表
    for(int i=0; i<(*ALG)->vertex_num; i++)
    {
        (*ALG)->adj_List[i].in = 0;
        (*ALG)->adj_List[i].data = G.vertex[i];
        (*ALG)->adj_List[i].head = NULL;
    }
    
    //构建邻接表
    for(int i=0; i<G.vertex_num; i++)
    {
        for(int j=0; j<G.vertex_num; j++)  //修正内层循环条件
        {
            if(G.arc[i][j] == 1)
            {
                e = (EdgeNode*)malloc(sizeof(EdgeNode));
                e->edge_vex = j;
                //将新节点插入到链表头部
                e->next = (*ALG)->adj_List[i].head;
                (*ALG)->adj_List[i].head = e;
                (*ALG)->adj_List[j].in++;  //目标顶点入度加1
            }
        }
    }
}

//拓扑排序
void topological_sort(Adj_List_Graph ALG)
{
    EdgeNode* e;
    int curr;
    int k;
    int count = 0;  //记录输出的顶点数
    
    //将所有入度为0的顶点入栈
    for(int i=0; i<ALG->vertex_num; i++)
    {
        if(ALG->adj_List[i].in == 0)
        {
            push(i);
        }
    }
    
    printf("拓扑排序结果: ");
    while(is_empty() != 1)  //栈非空
    {
        curr = pop();
        printf("V%d", ALG->adj_List[curr].data);
        count++;
        
        //将当前顶点的所有邻接点入度减1
        e = ALG->adj_List[curr].head;
        while(e != NULL)
        {
            k = e->edge_vex;
            if(--ALG->adj_List[k].in == 0)
            {
                push(k);
            }
            e = e->next;
        }
        
        if(is_empty() != 1)
            printf("->");
    }
    printf("\n");
    
    //检查是否有环
    if(count != ALG->vertex_num)
    {
        printf("图中存在环，无法进行拓扑排序\n");
    }
}

int main()  //修正函数名拼写
{
    Mat_Graph G;
    Adj_List_Graph ALG;
    
    create_graph(&G);
    create_adj_graph(G, &ALG);
    topological_sort(ALG);
    
    //释放动态分配的内存（实际应用中需要添加）
    return 0;
}
*/