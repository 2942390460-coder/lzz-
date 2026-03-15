#include<stdio.h>

int sum=0;
int sum_1( int n )
{
	int total = 0;
	int temp = 1;
    int i = 1;
	for( ; i <= n; i++ ){

		temp *= i;
		total += temp;
	}
    return total;
}



int main()
{
    int a;
    scanf("%d",&a);
    printf("1+2!...=%d",sum_1(a));
	return 0;
}


/*
int sum_1(int n)
{
	if(n==0）
	{
		return sum;
	}
	else
	{
		int temp=1;
		for(int i=n;i>0;i--)
		{
			temp*=i;
		}
		sum+=temp;
	}
	return sum_1(n-1);
}
*/

