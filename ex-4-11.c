/*
 * Add access to library functions like sin, exp, and pow.
 * See <math.h> in Appendix B, Section 4
 */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAXOP 100
#define NUMBER '0'
#define MAXVAL 100

int sp = 0;
double val[MAXVAL];


int getop(char []);
double push(double);
double pop(void);
double peek(void);
void swap(void);
void duplicate(void);
void clear(void);
void sine();
void power();
void expo();

int main()
{
	char s[MAXOP];
	double op;
	int type;

	printf("Press '?' to print the top element of the stack\n");
	printf("press 's' to  swap the element of the stack\n");
	printf("Press 'd' to duplicate the stack\n");
	printf("Press 'c' to clear the stack\n");
	printf("Press 'S' for sine\n Press 'P' for the power\n Press 'E' for exponential\n");
	while ((type = getop(s)) != EOF) {
		printf("hii A\n");
		printf("%d\n",type);
		switch(type) {
			case NUMBER:
				push(atof(s));
				break;
			case '+':
				push(pop() + pop());
				break;
			case '-':
				op = pop();
				push(pop() - op);
				break;
			case '*':
				push(pop() * pop());
				break;
			case '/':
				op = pop();
				if(op != 0.0)
					push(pop() / op);
				else
					printf("cant divide by zero\n");
				break;
			case '?': //to print the top element of stack
				printf("top element of the stack is %g\n", peek());
				break;
			case 's': //to swap the the content
				swap();
				break;
			case 'd': //to duplicate the stack
				duplicate();
				break;
			case 'c': //clear the stake 
				clear();
				break;
			case 'S':// sine function
				sine();
				break;
			case 'P':// power to the base
				power();
				break;
			case 'E':// Exponential value
				expo();
				break;
			case 0: //if an;y space comes
				break;
			case '\n':
				break;
			default:
				printf("Error: Unknown command:%s\n",s);
				break;
		}
	}
	return 0;
}

//pushing value on stack
double push(double f)
{
	if(sp < MAXVAL){
		return val[sp++] = f;
	} else{
		printf("Error: full stack , %g\n", f);
		return 0.0;
	}
}

//poping value from stack
double pop(void)
{
	if(sp > 0) {
		return val[sp--];
	}else {
		printf("Error: empty stack");
		return 0.0;
	}
}

//Receiving the input
int getop(char s[])
{
	static int lastc = 0;
	int i = 0;
	int c;

	if (lastc != 0) {
		c = lastc;
		lastc = 0;
	} else{
		c = getchar();
	}


	while (c  == ' ' || c == '\t') 
		c = getchar();

	s[0] = c;
	s[1] = '\0';

	if(!isdigit(c) && c != '.'){
		printf("C\n");
		return c;
	}

	if (isdigit(c)) {
		while(isdigit(s[++i] = c = getchar()))
			;
	}
	if (c == '.') {
		while(isdigit(s[++i] = c = getchar()))
			;
	}
	s[i] = '\0';
	lastc = c;
	printf("hii B\n");

	return NUMBER;
}

//to get top value of stack
double peek(void)
{
	if (sp > 0) {
		return val[sp-1];
	} else {
		printf("stack is empty\n");
		return 0.0;
	}
}

//swapping the value of stack
void swap(void)
{
	double temp;
	int i, j;

	if(sp > 1) {
		printf("two variable before swaping\n");
		for (i = sp - 1, j = 0;j < 2 && i - j >= 0; j++) {
			printf("sp : %d  value  %g \n ", i - j, val[i - j]);
		}

		temp = val[sp - 1];
		val[sp - 1] = val[sp - 2];
		val[sp - 2] = temp;

		printf("two variable after swaping \n");
		for(i = sp - 1, j = 0; j < 2 && i - j >= 0; j++) {
			printf(" sp : %d value : %g \n", i - j, val[i - j]);
		}
	}else {
		printf("Stack is empty\n");
	}
}

//duplicating the stack
void duplicate(void)
{
	if (sp > 0) {
		val[sp] = val[sp - 1];
		printf("Duplicated value at  : %d is : %g \n", sp, val[sp]);
	}else {
		printf("Stack is empty Cant duplicate\n");
	}
}

//clearing the stack
void clear(void)
{
	double i;
	while (sp > 0) {
		pop();
		printf("Clearing the stack : %d\n, vlaue : %g\n ", sp,val[sp]);
	}
	printf("Stack is cleared\n");
}

//sine function
void sine()
{
	printf("the value of sine  %g is : %g\n", val[sp - 1], sin ( val[sp - 1] * 3.1415926));
}

//power function
void power()
{
	printf("the value of base : %g, to the power : %g"
			"is : %g\n", val[sp - 1], val[sp - 2], pow( val[sp - 1], val[sp - 2]));
}

//exponent functin
void expo()
{
	printf("the value of exponent at %g is : %g\n", val[sp - 1], exp(val[sp - 1]));
}
