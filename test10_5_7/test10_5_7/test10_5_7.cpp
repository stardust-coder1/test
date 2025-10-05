#include<stdio.h>
int main()
{
	int i = 0;
	int j = 0;
	int k = 0;
	for (i = 1; i <= 9; i++)
	{
		for (j = 1; j <= 9; j++)
		{
			k = i * j;
			printf("%d * %d = %d  ", i, j, k);
		}
	}
	return 0;
}