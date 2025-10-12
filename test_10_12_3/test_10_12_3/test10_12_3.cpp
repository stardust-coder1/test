#include <stdio.h>
void aaa(int n)//定义“打印一个数的每一位”的函数为aaa
{
	if (n > 9)
	{
		aaa(n / 10);
	}
	printf("%d ", n % 10);

}
int main()
{
	int a = 54321;
	aaa(a);
	
	return 0;

}