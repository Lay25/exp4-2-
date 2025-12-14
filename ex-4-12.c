#include <stdio.h>
#include <string.h>

//function that called recursively for itoa
void itoa(int n, char c[])
{
	static int i = 0;

	if(n < 0){
		c[i++] = '-';
		n = - n;
	}

	if(n / 10)
		itoa(n / 10, c);

	c[i++] = n % 10 + '0';
	c[i] = '\0';
}

int main()
{
	int i;
	char s[100];

	printf("the the integer to convert into string\n");
	scanf("%d", &i);

	itoa(i, s);
	printf("the converted string is :%s\n", s);
	return 0;
}
