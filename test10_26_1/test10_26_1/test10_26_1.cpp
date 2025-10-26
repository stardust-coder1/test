#include<stdio.h>
int duo(int arr[], int n)//定义函数，找到数组中只出现一次的数
{
    int result = 0;
    for (int i = 0; i < n; i++)
    {
        result ^= arr[i];//异或所有元素
    }
    return result;
}
int main()
{
    int arr[] = { 1,2,3,4,5,4,3,2,1 };
    int n = sizeof(arr) / sizeof(arr[0]);
    int a = duo(arr, n);
    printf("只出现一次的数是：%d\n", a);
    return 0;
}

