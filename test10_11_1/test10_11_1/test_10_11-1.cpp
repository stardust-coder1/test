//#include<stdio.h>
//int main()
//{
//
//}
#define _CRT_SECURE_NO_WARNINGS 1
#include <stdbool.h>
#include <stdio.h>
#include <math.h>  // 用于sqrt()优化判断效率

// 判断是否为素数
bool is_prime(int a) {
    if (a <= 1) {
        return false;  // 小于等于1的数不是素数
    }
    // 优化：只需检查到sqrt(a)，且从2开始（1和自身无需检查）
    int sqrt_a = (int)sqrt(a);
    for (int i = 2; i <= sqrt_a; i++) {
        if (a % i == 0) {  // 若能被2到sqrt(a)之间的数整除，则不是素数
            return false;
        }
    }
    return true;  // 否则是素数
}

int main() {
    int n = 0;
    for (n = 100; n <= 200; n++) {
        bool isPrime = is_prime(n);  // 用合法变量名接收返回值
        if (isPrime) {
            printf("%d\n", n);  // 是素数则打印
        }
    }
    return 0;
}