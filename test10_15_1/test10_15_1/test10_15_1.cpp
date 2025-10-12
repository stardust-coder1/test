#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>

int aaa(int n)
{
	if (n / 10 == 0)
		return n;
	else
	{
		return (n % 10) + aaa(n / 10);
	}
}
int main()
{
	int a = 0;
	scanf("%d", &a);
	aaa(a);
	printf("%d", aaa(a));
	return 0;
}