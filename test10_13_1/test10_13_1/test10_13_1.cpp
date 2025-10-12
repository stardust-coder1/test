
#include <stdio.h>

// 迭代函数定义
int fib (int n) {
    if (n == 0) {
        return 0;  // 第0项为0
    }
    else if (n == 1) {
        return 1;  // 第1项为1
    }
    int a = 0, b = 1, c;  // 初始化前两项
    for (int i = 2; i <= n; i++) {
        c = a + b;  // 计算当前项
        a = b;      // 更新前一项
        b = c;      // 更新当前项
    }
    return b;
}

int main() {
    // 测试用例
    printf("迭代法：\n");
    printf("fib(5) = %d\n", fib(5));
    printf("fib(10) = %d\n", fib(10));
    printf("fib(2) = %d\n", fib(2));
    return 0;
}