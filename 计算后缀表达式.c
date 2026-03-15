#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

typedef int Elemtype;

typedef struct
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
stack* initStack()
{
    stack* L=(stack*)malloc(sizeof(stack));
    L->top=-1;
    L->data=(Elemtype*)malloc(sizeof(Elemtype)*MAXSIZE);
    return L;
}

int isEmpty(stack* L)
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

void push(stack* L,Elemtype e)
{
    if(L->top==MAXSIZE)
    {
        printf("栈已满，无法入栈\n");
        return;
    }
    L->top++;
    L->data[L->top]=e;
    return;
}

int  pop(stack*L)
{
    if(isEmpty(L))
    {
        printf("栈为空，无法出栈\n");
        exit(1);
    }
    L->top--;
    return L->data[L->top+1];
}

contentType GetToken(Elemtype* value,int *index)
{
    char symbol=erpr[*index];
    *index=*index+1;
    switch(symbol){
        case'(':
            return LEFT_PARE;
        case')':
            return RIGHT_PARE;
        case'+':
            return ADD;
        case'-':
            return SUB;
        case'*':
            return MUL;
        case'/':
            return DIV;
        case'%':
            return MOD;
        case'\0':
            return EOS;
        default:
            *value = symbol - '0';
            return NUM;
    }
}
int eval(stack *L)
{
    Elemtype value,op1,op2;
    int index=0;
    contentType token;
    token=GetToken(&value,&index);
    int result;
    while(token!=EOS)
    {
        if(token==NUM)
        {
            push(L,value);
        }
        else
        {
            op2=pop(L);
            op1=pop(L);
            switch(token){
                case ADD:
                    push(L,op1+op2);
                    break;
                case SUB:
                    push(L,op1-op2);
                    break;
                case MUL:
                    push(L,op1*op2);
                    break;
                case DIV:
                    push(L,op1/op2);
                    break;
                case MOD:
                    push(L,op1%op2);
                    break;
                default:
                    break;    
            }
        }
        token=GetToken(&value,&index);
    }
    result=pop(L);
    printf("%d\n",result);
    return 1;
}

int main()
{
    stack* L=initStack();
    eval(L);
    return 0;
}
/*
#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100

typedef int Elemtype;  // 修改为int类型，因为要存储计算结果

typedef struct
{
    Elemtype *data;
    int top;
} stack;

typedef enum
{
    LEFT_PARE, RIGHT_PARE,
    ADD, SUB, MUL, DIV, MOD,
    EOS, NUM
} contentType;

char erpr[] = "82/2+56*-";  // 后缀表达式: 8/2 + 5*6 -

stack* initStack()
{
    stack* L = (stack*)malloc(sizeof(stack));
    L->top = -1;
    L->data = (Elemtype*)malloc(sizeof(Elemtype)*MAXSIZE);
    return L;
}

// 修改isEmpty函数：栈为空返回1，不为空返回0
int isEmpty(stack* L)
{
    return (L->top == -1) ? 1 : 0;
}

void push(stack* L, Elemtype e)
{
    if(L->top == MAXSIZE - 1)  // 修正栈满判断条件
    {
        printf("栈已满，无法入栈\n");
        return;
    }
    L->top++;
    L->data[L->top] = e;
}

Elemtype pop(stack* L)  // 返回类型改为Elemtype
{
    if(isEmpty(L))
    {
        printf("栈为空，无法出栈\n");
        exit(1);  // 出错退出
    }
    L->top--;
    return L->data[L->top + 1];
}

contentType GetToken(Elemtype* value, int *index)  // 修改为获取数值
{
    char symbol = erpr[*index];
    *index = *index + 1;
    
    switch(symbol)
    {
        case'(': return LEFT_PARE;
        case')': return RIGHT_PARE;
        case'+': return ADD;
        case'-': return SUB;
        case'*': return MUL;
        case'/': return DIV;
        case'%': return MOD;
        case'\0': return EOS;
        default: 
            *value = symbol - '0';  // 将字符转换为数值
            return NUM;
    }
}

int eval(stack *L)
{
    Elemtype value, op1, op2;
    int index = 0;  // 初始化index
    contentType token;
    
    token = GetToken(&value, &index);
    while(token != EOS)
    {
        if(token == NUM)
        {
            push(L, value);  // 推入实际数值
        }
        else
        {
            op2 = pop(L);
            op1 = pop(L);
            
            // 根据token进行相应运算
            switch(token)
            {
                case ADD:
                    push(L, op1 + op2);
                    break;
                case SUB:
                    push(L, op1 - op2);
                    break;
                case MUL:
                    push(L, op1 * op2);
                    break;
                case DIV:
                    if(op2 == 0)
                    {
                        printf("错误：除数不能为0\n");
                        exit(1);
                    }
                    push(L, op1 / op2);  // 修正除法操作
                    break;
                case MOD:
                    push(L, op1 % op2);
                    break;
                default:
                    break;    
            }
        }
        token = GetToken(&value, &index);
    }
    
    int result = pop(L);
    printf("表达式 %s 的计算结果为: %d\n", erpr, result);
    return result;  // 返回结果
}

int main()
{
    stack* L = initStack();
    eval(L);
    
    // 释放内存
    free(L->data);
    free(L);
    
    return 0;
}
*/

