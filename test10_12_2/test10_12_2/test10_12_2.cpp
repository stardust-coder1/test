#include <stdio.h>
int fib(int n)
{
	if (n == 0 || n == 1)
		return n;
	else
		return fib(n - 1) + fib(n - 2);
}
int main()
{
	printf("递归法:\n");
	printf("第5个斐波那契数为%d\n", fib(5));
	printf("第10个斐波那契数为%d\n", fib(10));
	printf("第2个斐波那契数为%d\n", fib(2));
	return 0;
}