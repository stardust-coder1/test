#include <stdio.h>
void maopao(int arr[], int n)
{
	for (int i = 0; i < n - 1; i++)
	{
		int instep = 0;
		for (int j = 0; j < n - 1 - i; j++)
		{
			if (arr[j] >= arr[j + 1])
			{
				int a = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = a;
				instep = 1;
			}
		}
		if (instep == 0)
			break;
	}
}
int main()
{
	int arr[] = { 6,7,89,3,5,9 };
	int n = sizeof(arr) / sizeof(arr[0]);
	maopao(arr, n);
	printf("排序后的值为:\n");
	for (int i = 0; i <= n - 1; i++)
	{
		printf("%d ", arr[i]);
	}
	return 0;
}