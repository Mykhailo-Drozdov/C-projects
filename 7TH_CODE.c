#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>


int main(void) {
	printf("try to guess the hidden number\n");
	printf("you have a total of 10 tries\n");
	srand(time(NULL));
	int number_to_guess;
	number_to_guess = rand() % 101;

	int tries = 10; //tries quantity
	while (tries >= 0) {


		printf("\nyour guess: ");
		int users_guess;
		scanf(" %d", &users_guess);
		if (tries != 0) {
			if (users_guess == number_to_guess) {
				int guesses_it_took;
				tries = tries - 1; //counter in the end
				guesses_it_took = 10 - tries;
				if (guesses_it_took <= 1) {
					printf("you guessed the number \"%d\" within the \"%d\" guess right\n\n", number_to_guess, guesses_it_took);
				} //for if
				else {
					printf("you guessed the number \"%d\" within the \"%d\" guesses right\n\n", number_to_guess, guesses_it_took);
				}
				break;
			} //for if

			else {
				if (users_guess > number_to_guess) {
					printf("your guess should be lower");
				} //for if
				else if (users_guess < number_to_guess) {
					printf("your guess should be higher");
				}
			} //for else

		} //for if count is bigger than 0
		else {

			printf("sorry you did not guess the number and you have no more tries available\n\n");
			break;
		} //for else
		tries = tries - 1;
		printf("\nyou have \"%d\" tries remaining\n", tries);
	} //for while
	return 0;
} //for main
