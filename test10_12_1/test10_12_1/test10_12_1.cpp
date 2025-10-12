#include<stdio.h>
int Fun(int n)
{
	if (n == 5)
		return 2;
	else
		return 2 * Fun(n + 1);
}
int main()
{
	int b = 0;
	int a = 2;
	b = Fun(a);
	printf("%d", b);
	return 0;

}