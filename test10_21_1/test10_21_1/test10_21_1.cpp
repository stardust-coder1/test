#include <stdio.h>
int main()
{
	int a = 6;
	int b = 7;
	a = a ^ b;
	b = b ^ a;
	a = a ^ b;
	printf("交换后a为：%d,b为%d", a, b);
	return 0;
}