#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
int main()
{
	int n = 0;
	int a = 0;
	scanf("%d", &n);
	do
	{
		++a;
		n = n / 10;
	} while (n);
	printf("%d",a);
	return 0;


}