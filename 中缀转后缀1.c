#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#define MAXSIZE 100

typedef char Elemtype;
typedef enum
{
    LEFT_PARE, RIGHT_PARE,
    ADD,SUB,MUL,DIV,MOD,
    EOS,NUM
}contentType;

typedef struct
{
    contentType* data;
    int top;
}stack;


char erpr[]="9+(3-1)*3+8/2";
stack* initStack()
{
    stack* L=(stack*)malloc(sizeof(stack));
    L->top=-1;
    L->data=(contentType*)malloc(sizeof(contentType)*MAXSIZE);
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

void printf_token(contentType L)
{
    switch (L)
    {
    case ADD:
        printf("+");
        break;
    case SUB:
        printf("-");
        break;
    case MUL:
        printf("*");
        break;
    case DIV:
        printf("/");
        break;
    case MOD:
        printf("%");
    default:
        break;
    }
}

void postfix(stack *L)
{
    int in_stack[]={0,19,12,12,13,13,13,0};
    int out_stack[]={20,19,12,12,13,13,13,0};
    contentType token;
    char value;
    int index=0;
    push(L,EOS);
    token=GetToken(&value,&index);
    while(token!='\0')
    {
        if(token==NUM)
        {
            printf("%d",value);
        }
        else if(token==RIGHT_PARE)
        {
            contentType a;
            while(L->data[L->top]!=LEFT_PARE)
            {
                a=pop(L);
                printf_token(a);
            }
            a=pop(L);
        }
        else{
            if(in_stack[L->data[L->top]]>=out_stack[token])
            {
                contentType c=pop(L);
                printf_token(c);
            }
            else{
                push(L,token);
            }
        }
        token=GetToken(&value,&index);
    }
    while(!isEmpty(L))
    {
        contentType b;
        if(L->data[L->top]!=EOS)
        {
            b=pop(L);
            printf_token(b);
        }
    }
    return;

}