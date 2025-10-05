#include <stdio.h>
#include <math.h>
int main()
{
	
	int j,k;
	double sum = 0.0;
	for (j = 1; j <= 100; j++)
	{
		k = pow(-1, j - 1);
		sum = sum + 1.0/ j * k;
	}
	printf("%lf", sum);
	return 0;
}