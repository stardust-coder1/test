#include <stdio.h>
int cifang(int n)
{
	if (n  == 1||n ==0)
	{
		return n;
	}
	else
	{
		return cifang(n - 1) * n;
	}		
}
int main()
{
	int a = 3;
	int b = cifang(a);
	printf("%d", b);
	return 0;
}

