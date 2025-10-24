#define _CRT_SECURE_NO_WARNINGS 1
#include <stdio.h>

int main()
{
    char ch;
    while (scanf("%c\n", &ch) != EOF)
    {
        ch = ch + 32;
        printf("%c\n", ch);
    }

    return 0;
}