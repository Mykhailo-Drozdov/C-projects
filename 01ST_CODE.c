#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
int main(void) {
	int number1;
	printf("pic ur number: ");
	scanf("%d", &number1);
	
	int number2;
    printf("pic ur 2nd number : ");
	scanf("%d", &number2);
    
	char operation;
	printf("pic ur operation: ");
	scanf(" %c", &operation);

	int sum;
	if (operation == '+') {
		sum = number1 + number2;
	}
	else if (operation == '-') {
		sum = number1 - number2;
	}
	else if (operation == '*') {
		sum = number1 * number2;
	}
	else if (operation == '/') {
		if (number2 != 0) {
			sum = number1 / number2;
		}
		else if (number2 == 0) {
			printf("Can not divide by 0");
		}

	}
	printf("%d\n", sum);
}
