#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    
    srand(time(NULL));
    int number_to_guess;
    number_to_guess = rand() %101;

    int assumed_number;
    printf("try to guess the number from 0 to 100\nyour guess: ");
    
    while (1) {
        if (scanf(" %d", &assumed_number) == 1) {
            if (assumed_number == number_to_guess) {
                printf("\nyour guess was correct\nyour last guess was: %d\nthe actual number was: %d", assumed_number, number_to_guess);
                break;
            }

            else if (assumed_number != number_to_guess) {
                if (assumed_number > number_to_guess) {
                    printf("your guess is higher than number\n");
                }
                else if (assumed_number < number_to_guess) {
                    printf("your guess is lower than number\n");
                }
            }
        }
        else {
            printf("this ain't a number\n");
        }
        while (getchar() != '\n');
        printf("try another one: ");
    }
return 0;
}
