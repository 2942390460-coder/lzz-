#include<stdio.h>
#include<stdlib.h>
//直接插入排序

void insertsort(int A[],int n)
{
    int i,j,temp;
    for(i=1;i<n;i++)
    {
        if(A[i]<A[i-1])
        {
            temp=A[i];
            for(j=i-1;j>=0 && A[j]>temp;--j)
            {
                A[j+1]=A[j];
            }
            A[j+1]=temp;
        }
    }
}
//折中插入排序
void insertsort_1(int A[],int n)
{
    int i,j,low,mid,high;
    for(int i=2;i<n;i++)
    {
        low=1;
        high=i-1;
        A[0]=A[i];
        while(high<=low)
        {
            mid=(low+high)%2;
            if (A[0]>A[mid])
            {
                high=mid-1;
            }
            else{
                low=mid+1;
            }
        }
        for(j=n-1;j>low;j--)
        {
            A[j+1]=A[j];
        }
        A[low]=A[0];
    }
}
//希尔排序
void Shellsort(int A[],int n)
{
    int d,i,j,temp;
    for(d=n/2;d>=1;d=d/2)
    {
        for(i=d+1;i<=n;i=i+1)
        {
            if(A[i]<A[i-d])
            {
                temp=A[i];
                for(j=i-d;j>=0 && A[j]>temp;j=j-d)
                {
                    A[j+d]=A[j];
                }
            }
            A[j+d]=temp;
        }
    }
}
//冒泡排序
void swap(int *a,int *b)
{
    int temp;
    temp=*a;
    *a=*b;
    *b=temp;
}

void Bubblesort(int A[],int n)
{
    for(int i=0;i<n-1;i++)
    {
        for(int j=n-1;j>i;j--)
        {
            if(A[j-1]>A[j])
            {
                swap(&A[j-1],&A[j]);
            }
        }
    }
}
//快速排序
int partition(int A[],int low,int high)
{
    int temp=A[low];
    while(low<high)
    {
        while(low<high && A[high]>=temp)
        {
            high--;
        }
        A[high]=A[low];
        while(low<high && A[low]<=temp)
        {
            low++;
        }
        A[low]=A[high];
    }
    A[low]=temp;
    return low;
}

void Qsort(int A[],int low,int high)
{
    if(low<high)
    {
        int pivotkey=partition(A,low,high);
        Qsort(A,low,pivotkey-1);
        Qsort(A,pivotkey+1,high);
    }
}
//简单选择排序，顺序表
void Esort(int A[],int n)
{
    for(int i=0;i<n-1;i++)
    {
        int min;
        min=i;
        for(int j=i+1;j<n;j++)
        {
            if(A[j]<A[min])
            {
                min=j;
            }
        }
        if(min!=i)
        {
            swap(&A[min],&A[i]);
        }
    }
}
//简单选择排序，单链表
typedef struct Node
{
    struct Node* next;
    int data;
}Node;

void esort(Node* L)
{
    Node* current=L;
    while (current!=NULL)
    {
        Node* minNode=current;
        Node* temp=current->next;
        while(temp!=NULL)
        {
            if(temp->data<minNode->data)
            {
                minNode=temp;
            }
            temp=temp->next;
        }
        int minnode=minNode->data;
        minNode->data=current->data;
        current->data=minnode;
        current=current->next;
    }
}
//堆排序（大根堆）
void buildmaxheap(int A[],int len)
{
    for(int i=len/2;i>0;i--)
    {
        headadjust(A,i,len);
    }
}

void headadjust(int A[],int k,int len)
{
    A[0]=A[k];
    for(int i=k*2;i<=len;i=i*2)
    {
        if(i<len && A[i]<A[i+1])//找出最大的孩子
        {
            i++;
        }
        if(A[k]>A[i])
        {
            break;
        }
        else{
            A[k]=A[i];//交换位置
            k=i;//判断下面的孩子里面是否调整，把k看成父节点
        }
    }
    A[k]=A[0];
}

void heapsort(int A[],int len)
{
    buildmaxheap(A,len);
    for(int i=len;i>1;i--)
    {
        swap(&A[1],&A[i]);
        headadjust(A,1,i-1);
    }
}

//堆排序（小根堆）
void buildmaxheap(int A[],int len)
{
    for(int i=len/2;i>0;i--)
    {
        headadjust(A,i,len);
    }
}

void headadjust(int A[],int k,int len)
{
    A[0]=A[k];
    for(int i=k*2;i<=len;i=i*2)
    {
        if(i<len && A[i]>A[i+1])//找出最小的孩子
        {
            i++;
        }
        if(A[k]<=A[i])
        {
            break;
        }
        else{
            A[k]=A[i];//交换位置
            k=i;//判断下面的孩子里面是否调整，把k看成父节点，，，，，继续向下调整
        }
    }
    A[k]=A[0];
}

void heapsort(int A[],int len)
{
    buildmaxheap(A,len);
    for(int i=len;i>1;i--)
    {
        swap(&A[1],&A[i]);
        headadjust(A,1,i-1);
    }
}

//归并排序法
int *B=(int*)malloc(n * sizeof(int));

void merge(int A[],int low,int mid,int high)
{
    int i,j,k;
    for(i=low;i<high;i++)
    {
        B[i]=A[i];
    }
    for(i=low,j=mid,k=i;i<mid && j<high;k++)
    {
        if(B[i]<=B[j])
        {
            A[i]=B[i++];
        }
        else
        {
            B[j++]=A[i];
        }
    }
    while(i<mid)
    {
        A[k++]=B[i++];
    }
    while(j<high)
    {
        A[k++]=B[j++];
    }
}

void mergesort(int A[],int low,int high)
{
    if(low<high)
    {
        int mid=(low+high)/2;
        mergesort(A,low,mid);
        mergesort(A,mid+1,high);
        merge(A,low,mid,high);
    }
}


