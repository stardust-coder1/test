#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
int main()
{
	int a[10] = { 0 };
	double sum = 0;
	double b = 0;
	for (int i = 0; i < 10; i++)
	{
		scanf("%d", &a[i]);
		sum += a[i];
	}
	b = sum / 10;
	printf("%lf", b);
	return 0;
}