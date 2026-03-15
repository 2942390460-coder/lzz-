#include <stdio.h>
#include<time.h>

int sum_1(int n)
{
	int sum=0;
	for(int i=1;i<=n;i++)
	{
		sum+=i;
	}
	return sum;
}

int sum_2(int n)
{
	return n*(n+1)/2;
}


int main()
{
	clock_t t;
	t=clock();
	int sum=sum_1(100);
	t=clock()-t;
	printf("用时%f 秒\n",((float)t)/CLOCKS_PER_SEC);
	
	t=clock();
	int sum2=sum_2(100);
	t=clock()-t;
	printf("用时%f 秒\n",((float)t)/CLOCKS_PER_SEC);
	return 0;
}
