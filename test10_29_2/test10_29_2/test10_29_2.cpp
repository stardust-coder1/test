//#define _CRT_SECURE_NO_WARNINGS 1
//#include <stdio.h>
//
//int main()
//{
//    char arr[10000] = { 0 };
//    fgets(arr,10000, stdin);
//    int n = sizeof(arr) / sizeof(arr[0]);
//    for (int i = 0; i < n; i++)
//    {
//        scanf("%c", &arr[i]);
//    }
//    for (int i = n - 1; i > 0; i--)
//    {
//        printf("%c", arr[i]);
//    }
//    return 0;
//}
#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>

int main() 
{
    int i = 0;
    float a = 0, b = 0, c = 0;
    while (scanf("%8d;%f,%f,%f\n", &i, &a, &b, &c) != EOF)
    {
        if (a >= 0 && a <= 100 && b >= 0 && b <= 100 && c >= 0 && c <= 100)
        {
            printf("The each subject score of No. %d is %0.2f,%0.2f,%0.2f.", i, a, b, c);
        }
    }
    return 0;
}