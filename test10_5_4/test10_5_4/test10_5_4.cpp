//#include <stdio.h>
//int main()
//{
//	int i = 1;
//	for (i = 1; i <= 100; i++)
//	{
//		if (i % 10 == 9)
//		{
//			printf("%d\n", i);
//		}
//		else if (i / 10 == 9)
//			printf("%d\n", i);
//	}
//	return 0;
//}
#include <stdio.h>
int main()
{
	int i = 0;
	
	for (i = 1000; i <= 2000; i++)
	{
		if ((i % 4 == 0 && i % 100 != 0)||(i%400==0))
			printf("%d\n", i);
		
	}
	return 0;
	
}