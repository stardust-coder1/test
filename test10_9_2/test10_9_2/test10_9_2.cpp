#include <stdio.h>

// 二分查找函数
int bin_search(int arr[], int left, int right, int key) {
    // 当左边界小于等于右边界时，继续查找
    while (left <= right) {
        // 计算中间位置下标
        int mid = left + (right - left) / 2;
        // 如果中间元素等于目标值，返回中间下标
        if (arr[mid] == key) {
            return mid;
        }
        // 如果中间元素小于目标值，说明目标值在右半部分，调整左边界
        else if (arr[mid] < key) {
            left = mid + 1;
        }
        // 如果中间元素大于目标值，说明目标值在左半部分，调整右边界
        else {
            right = mid - 1;
        }
    }
    // 循环结束仍未找到，返回 -1
    return -1;
}

int main() {
    // 示例升序数组
    int arr[] = { 1, 3, 5, 7, 9, 11, 13, 15 };
    int n = sizeof(arr) / sizeof(arr[0]);
    int key = 7; // 要查找的目标值

    int result = bin_search(arr, 0, n - 1, key);

    if (result != -1) {
        printf("找到啦！目标值 %d 的下标是 %d\n", key, result);
    }
    else {
        printf("没找到目标值 %d 呢\n", key);
    }

    return 0;
}