#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
int main()
{
	int a, b = 0;
	int max = 1;
	scanf("%d %d", &a, &b);
	for (int i = 1;i<=a; i++)
	{
		if (a % i == 0 && b % i == 0)
		{
			if (i > max)
			{
				max = i;
				
			}
		}
		printf("%d\n", max);
	}
	return 0;
}