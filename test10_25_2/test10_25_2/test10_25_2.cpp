#include <stdio.h>
int main()
{
	int str[10] = { 1,2,3,4,5,6,7,8,9,10 };
	int* p = &str[0];
	int i = 0;
	int sz = sizeof(str) / sizeof(str[0]);
	for (i; i < sz; i++)
	{
		printf("%d ", *(p + i));
	}
	return 0;

}
//#include <stdio.h>
//int main()
//{
//	int arr[10] = { 1,2,3,4,5,6,7,8,9,10 };
//	int* p = &arr[0];
//	int i = 0;
//	int sz = sizeof(arr) / sizeof(arr[0]);
//	for (i = 0; i < sz; i++)
//	{
//		printf("%d", *(p + 1));
//	}
//	return 0;
//}