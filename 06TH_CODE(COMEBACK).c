#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

int main(void) {
	int number1;
	int number2;
	char operation;
	int result;
	
	while (1){

	printf("\nwrite ur 1st number down: ");
	scanf(" %d", &number1);

	printf("\nwrite ur 2nd number down: ");
	scanf(" %d", &number2);

	printf("choose ur operation: ");
	scanf(" %c", &operation);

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
		else {
			printf("you can not divide by zero");
			continue; //goes to the very top of the cycle and avoids line  42
		}
	}
	printf("\n\"%d\" is your answer\n\n", result);
	char cycle[50];
	printf("do you want to continue (yes/no)?: ");
	scanf(" %s", cycle);
	if (strcmp(cycle, "no")==0) {
		break;
	}
	else {
	}

	}
    
}
