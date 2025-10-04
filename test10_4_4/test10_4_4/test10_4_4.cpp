#include <stdio.h>
int main()
{
	int i = 1;
	int sum = 0;
	for (i = 1; i <= 100; i++)
	{
		if (i % 3 == 0)
			sum = sum + i;
		

	}
	printf("%d\n", sum);
	return 0;
}