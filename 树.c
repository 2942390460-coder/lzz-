#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
typedef char TreeType;
typedef struct TreeNode
{
    TreeType data;
    struct TreeNode *lchild;
    struct TreeNode *rchild;
}TreeNode;

typedef struct 
{
    TreeNode** data;  // 改为存储TreeNode*的指针
    int front;
    int rear;
}Queue;

typedef TreeNode* BiTree;

char str[]="ABDH#K###E##CFI###G#J##";
int idx=0;

void createTree(BiTree *T)//造树
{
    TreeType ch;
    ch=str[idx++];//获取字符
    if(ch=='#')
    {
        *T=NULL;//节点的地址为空
    }
    else
    {
        *T=(BiTree)malloc(sizeof(TreeNode));
        (*T)->data=ch;
        createTree(&(*T)->lchild);//传入左节点的地址
        createTree(&(*T)->rchild);//传入右节点的地址
    }
}

//初始化队列
Queue* initQueue()
{
    Queue *q=(Queue*)malloc(sizeof(Queue));
    q->data=(TreeNode**)malloc(sizeof(TreeNode*)*MAXSIZE);  // 分配节点指针数组
    q->front=0;
    q->rear=0;
    return q;
}

//判断队列是否为空
int isEmpty(Queue *q)
{
    return q->front==q->rear;
}

//入队
int enqueue(Queue *q, TreeNode* node)  // 入队的是树节点指针
{
    if((q->rear+1)%MAXSIZE==q->front)
    {
        printf("队列已满\n");
        return 0;
    }
    q->data[q->rear] = node;
    q->rear=(q->rear+1)%MAXSIZE;
    return 1;
}

//出队
int dequeue(Queue *q, TreeNode** node)  // 出队的是树节点指针
{
    if(q->front==q->rear)
    {
        printf("空队列\n");
        return 0;
    }
    *node = q->data[q->front];
    q->front=(q->front+1)%MAXSIZE;
    return 1;
}

//获取队列元素数量（修正计算方式）
int queueSize(Queue *q)
{
    return (q->rear - q->front + MAXSIZE) % MAXSIZE;
}

//计算二叉树最大深度（层次遍历方法）
int maxDepth(TreeNode *root)
{
    if (root == NULL)
    {
        return 0;
    }
    
    int depth = 0;
    Queue *q = initQueue();
    enqueue(q, root);
    
    while (!isEmpty(q))
    {
        int count = queueSize(q);  // 获取当前层的节点数
        depth++;  // 每处理一层，深度加1
        
        // 处理当前层的所有节点
        while(count > 0)
        {
            TreeNode* curr;
            dequeue(q, &curr);
            
            // 左孩子入队
            if(curr->lchild != NULL)
            {
                enqueue(q, curr->lchild);
            }
            // 右孩子入队
            if (curr->rchild != NULL)
            {
                enqueue(q, curr->rchild);
            }
            
            count--;
        }
    }
    
    return depth;
}
void  preorderTraverse(BiTree T)//树的前序遍历
{
    if(T==NULL)
    {
        return;
    }
    printf("T->data");
    preorderTraverse(T->lchild);
    preorderTraverse(T->rchild);
}

int main()
{
    BiTree T;
    createTree(&T);
    printf("二叉树的最大深度为: %d\n", maxDepth(T));
    return 0;
}
