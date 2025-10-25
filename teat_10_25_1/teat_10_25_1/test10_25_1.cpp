//#include <stdio.h>
//int main()
//{
//    int i = 1;
//    while (i <= 10)
//    {
//        if (i == 5)
//            break;//当i等于5后，就执行break，循环就终止了
//        printf("%d ", i);
//        i = i + 1;
//    }
//    return 0;
//}
#include <stdio.h>
int main()
{
    int i = 1;
    while (i <= 10)
    {
        if (i == 5)
            //当i等于5后,就执行continue,直接跳过continue的代码,去循环的判断的地方
            //因为这里跳过了i = i+1,所以i一直为5,程序陷入死循环
            continue;
        printf("%d ", i);
        i = i + 1;
    }
    return 0;
}