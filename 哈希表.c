#include<stdio.h>
#include<stdlib.h>
#define NUM 5
typedef struct HashList
{
    int num;
    char* data;
}HashList;

HashList* initList()
{
    HashList* list=(HashList*)malloc(sizeof(HashList));
    list->num=0;
    list->data=(char*)malloc(sizeof(char)*NUM);
    for(int i=0;i<NUM;i++)
    {
        list->data[i]=0;
    }
    return list;
}

int Hash(char L)
{
    return L%NUM;
}

int put(char L,HashList* list)
{
    int index=Hash(L);
    if(list->data[index]=0)
    {
        list->data[index]=L;
    }
    else
    {
        int count=0;
        while(list->data[index]!=0)
        {
            count++;
            index=Hash(count+Hash(L));
        }
        list->data[index]=L;
    }
    return 1;
}
