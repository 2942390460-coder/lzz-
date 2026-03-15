#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
typedef int Elemtype;
typedef struct stack
{
    Elemtype *data;
    int top;
}stack;

typedef enum
{
    LEFT_PARE, RIGHT_PARE,
    ADD,SUB,MUL,DIV,MOD,
    EOS,NUM
}contentType;
char erpr[]="82/2+56*-";

//初始化
stack* initNode()
{
    stack *L=(stack*)malloc(sizeof(stack));
    L->data=(Elemtype*)malloc(sizeof(Elemtype)*MAXSIZE);
    L->top=-1;
    return L;
}
int isEmpty(stack*L)
{
    if(L->top==-1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
//进栈
int push(stack*p,Elemtype e)
{
    if(p->top>=MAXSIZE-1)
    {
        printf("栈已满\n");
        return 0;
    }
    p->top++;
    p->data[p->top]=e;
    return 1;
}
//出栈
int pop(stack *p,Elemtype *e)
{
    if(p->top==-1)
    {
        printf("空栈\n");
        return 0;
    }
    *e=p->data[p->top];
    p->top--;
    return 1;
}
//得到栈顶元素
int Getfront(stack *p)
{
    if(p->top==-1)
    {
        printf("空栈\n");
        return 0;
    }
    int e;
    e=p->data[p->top];
    return e;
}
contentType getToken(char *symbol,int *index)
{
    *symbol=erpr[*index];
    *index=*index+1;
    switch(*symbol)
    {
        case'(':return LEFT_PARE;
        case')':return RIGHT_PARE;
        case'+':return ADD;
        case'-':return SUB;
        case'*':return MUL;
        case'/':return DIV;
        case'%':return MOD;
        case'\0':return EOS;
        default:return NUM;
    }
}
int eval(stack *s)
{
    int index=0;
    int op1,op2,result;
    char symbol;
    contentType token;
    token=getToken(&symbol,&index);
    while(token!=EOS)
    {
        if(token==NUM)
        {
            push(s,symbol-'0');
        }
        else
        {
            pop(s,&op2);
            pop(s,&op1);
            switch (token)
            {
            case ADD:
                push(s,op1+op2);
                break;
            case SUB:
                push(s,op1-op2);
                break;
            case MUL:
                push(s,op1*op2);
                break;
            case DIV:
                push(s,op1/op2);
                break;
            case MOD:
                push(s,op1%op2);
                break;
            }
        }
        token=getToken(&symbol,&index);
    }
    pop(s,&result);
    printf("%d\n",result);
    return 1;
}
int main()
{
    stack*s=initNode();
    eval(s);
    return 0;
}