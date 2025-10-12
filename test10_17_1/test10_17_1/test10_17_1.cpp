#include<stdio.h>
int jiecheng(int n)
{
	if (n == 0)
		return 1;
	else
	{
		int sum = 1;
		for (int i = 1; i <= n; i++)
		{
			sum *= i;
		}
		return sum;
	}
}
int main()
{
	int a = 5;
	jiecheng(5);
	printf("%d", jiecheng(5));
	return 0;
}
