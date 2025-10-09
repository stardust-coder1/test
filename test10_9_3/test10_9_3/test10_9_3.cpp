#define _CRT_SECURE_NO_WARNINGS 1
#include <stdbool.h>
#include<stdio.h>
bool is_prime(int a)
{
	if (a <= 1)
		return false;
	else
	{
		for (int i = 1; i <= a; i++)
		{
			if (a % i == 0)
			{
				return false;
			}
		}
		return true;
	}
}
int main()
{
	int n = 0;
	for (n = 100; n <= 200; n ++)
	{
		
		bool isprime= is_prime(n);
		
		if(isprime)
			printf("%d\n", n);
	}
	
	return 0;
}