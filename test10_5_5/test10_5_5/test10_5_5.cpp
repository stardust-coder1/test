#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>

int main()
{
    int num, max, i = 0;
    // 输入第一个数并初始化max
    scanf("%d", &num);
    max = num;
    // 循环输入剩余9个数，依次比较并更新max
    for (i = 1; i < 10; i++) 
    {
        scanf("%d", &num);
        if (num > max) 
        {
            max = num;
        }
    }
    printf("最大值是：%d\n", max);
    return 0;
}