#include <stdio.h>

// 1. 初始化数组为全0：接收数组和长度，直接修改数组元素
void init(int arr[], int len) {
    for (int i = 0; i < len; i++) {
        arr[i] = 0;
    }
}

// 2. 打印数组元素：接收数组和长度，逐个打印
void print(int arr[], int len) {
    for (int i = 0; i < len; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// 3. 逆置数组元素：用“双指针”交换首尾元素，逐步向中间靠拢
void reverse(int arr[], int len) {
    int left = 0;        // 左指针（起始于数组开头）
    int right = len - 1; // 右指针（起始于数组末尾）
    while (left < right) {
        // 交换左右指针指向的元素
        int temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
        left++;  // 左指针右移
        right--; // 右指针左移
    }
}

int main() {
    int arr[10]; // 定义长度为10的整型数组
    int len = sizeof(arr) / sizeof(arr[0]); // 计算数组长度

    // 测试“初始化”
    init(arr, len);
    printf("初始化后的数组：");
    print(arr, len);

    // 为测试“逆置”，先给数组赋值（1~10）
    for (int i = 0; i < len; i++) {
        arr[i] = i + 1;
    }
    printf("赋值后的数组：");
    print(arr, len);

    // 测试“逆置”
    reverse(arr, len);
    printf("逆置后的数组：");
    print(arr, len);

    return 0;
}