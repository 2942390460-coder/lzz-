#include<stdio.h>

void swap(int *a,int *b)
{
    int temp;
    temp=*a;
    *a=*b;
    *b=temp;
}

void swap_1(int a,int b)
{
    int temp;
    temp=a;
    a=b;
    b=temp;
}

int main()
{
    int a,b;
    a=10;
    b=100;
    printf("%d %d\n",a,b);
    swap_1(a,b);
    printf("%d %d\n",a,b);
    swap(&a,&b);
    printf("%d %d\n",a,b);
    int A[5];
    for(int i=0;i<5;i++)
    {
        A[i]=i;
    }
    for(int n=0;n<5;n++)
    {
        printf("%d ",A[n]);
    }
    printf("\n");
    swap_1(A[2],A[3]);
    for(int n=0;n<5;n++)
    {
        printf("%d ",A[n]);
    }
    printf("\n");
    swap(&A[2],&A[3]);
    for(int n=0;n<5;n++)
    {
        printf("%d ",A[n]);
    }
    printf("\n");
    return 0;
}