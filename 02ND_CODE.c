#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>


int main(void) {
int cycle = 1;
while (cycle) {
	double number1;
	printf("Pic ur 1st number: ");
	scanf("%lf", &number1);

	double number2;
	printf("pic ur 2nd number: ");
	scanf("%lf", &number2);

	char operation;
	printf("pic ur operation: ");
	scanf(" %c", &operation);

	if ((operation == '+') || (operation == '-') || (operation == '*') || (operation == '/')) {
		double result;
		if (operation == '+') {
			result = number1 + number2;
		}
		else if (operation == '-') {
			result = number1 - number2;
		}
		else if (operation == '*') {
			result = number1 * number2;
		}
		else if (operation == '/') {
			if (number2 != 0) {
				result = number1 / number2;
			}
			else if (number2 == 0) {
				printf("can not divide by 0");
			}
		}
printf("%g", result);
	}
	else {
		printf("sorry can not calculate it yet\n");
	}
char useg[20];
printf("type 'EXIT' OR 'Exit' ot 'exit' to exit the calculator or use any other key to proceed: ");
scanf("%s", useg);
if (!strcmp(strlwr(useg) , "exit")) {
    cycle = 0;
}
}
}
