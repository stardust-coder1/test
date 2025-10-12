#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>
int aaa(int a)//将n次方的函数命名为aaa
{
	int n = 2;
	if (a == 0)
		return 1;
	else
		return n * aaa(a - 1);
}
int main()
{
	int k = 0;
	scanf("%d", &k);
	aaa(k);
	printf("%d", aaa(k));
	return 0;
}