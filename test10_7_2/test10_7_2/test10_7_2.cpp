#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
int main()
{
	int a[10] = { 1,2,3,4,5,6,7,8,9,10 };
	int b[10] = { 10,9,8,7,6,5,4,3,2,1};
	for (int i = 0; i < 10; i++)
	{
		int n = 0;//引入一个变量
		n = a[i];
		a[i] = b[i];
		b[i] = n;
	}
	for (int j = 0; j < 10; j++)
	{
		printf("a的数组变量是%d\n", a[j]);
	}
	printf("\n") ;
	for (int j = 0; j < 10; j++)
	{
		printf("b的数组变量是%d\n", b[j]);
	}
	return 0;

}