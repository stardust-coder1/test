#define _CRT_SECURE_NO_WARNINGS 1

#include<stdio.h>

void run_nian(int year)

{

	if (year % 4 == 0 && year % 100 != 0 || year % 400 == 0)

		printf("ÊÇÈòÄê");

}

int main()

{

	int a = 0;

	scanf("%d", &a);

	run_nian(a);

	return 0;

}