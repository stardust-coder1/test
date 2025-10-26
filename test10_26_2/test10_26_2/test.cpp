#include <stdio.h>

// 打印二进制的奇数位（从右数1、3、5...位）
void printOddBits(int num) {
    printf("奇数位（从右数1、3、5...位）：");
    // 假设32位整数，从最高奇数位（第31位）遍历到最低奇数位（第1位）
    for (int i = 31; i >= 1; i -= 2) {
        // 提取第i位的值（0或1）
        int bit = (num >> (i - 1)) & 1;
        printf("%d", bit);
    }
    printf("\n");
}

// 打印二进制的偶数位（从右数2、4、6...位）
void printEvenBits(int num) {
    printf("偶数位（从右数2、4、6...位）：");
    // 从最高偶数位（第32位）遍历到最低偶数位（第2位）
    for (int i = 32; i >= 2; i -= 2) {
        int bit = (num >> (i - 1)) & 1;
        printf("%d", bit);
    }
    printf("\n");
}

int main() {
    int num;
    printf("请输入一个整数：");
    scanf("%d", &num);

    printOddBits(num);
    printEvenBits(num);

    return 0;
}