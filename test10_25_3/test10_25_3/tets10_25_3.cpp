#include <stdio.h>
int jianfa(char* s)
{
	char* p = s;
	while (*p != '\0')
		p++;
	return p - s;
}
int main()
{
	char str[10] = { 0 };
	fgets(str, 10, stdin);
	int a = jianfa(str);
	printf("%d", a);
	return 0;
}