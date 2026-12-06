#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main(void) {

	srand(time(NULL));

	char cards[52];


	for (int i = 0; i < 52; i++) {
		cards[i] = i + 1;
	}
	for (int j = 0; j < 52; j++) {
		int random_card = rand() % 52;
		int cards_copy;
		cards_copy = cards[j]; // 3rd variable to change places of the numbers
		cards[j] = cards[random_card];
		cards[random_card] = cards_copy;
	}
	int total = 0;
	const char* card_names[] = { "Ace" , "2", "3" , "4" , "5" , "6" , "7" , "8" , "9" , "10" , "Jack" , "Queen" , "King" };
	int card_evaluation_choice = 0;

	int deck_index = 0; // Global counter for cards in the deck

	for (int k = 0; k < 3; k++) {

		int card_evaluation = (cards[deck_index] - 1) % 13 + 1; // so when it reaches 13, 13 % 13 does not give 0 but gives 13
		deck_index++;

		printf("you received: %s\n", card_names[card_evaluation - 1]);

		if (card_evaluation == 1) {
			card_evaluation_choice = 11;
			card_evaluation = card_evaluation_choice;
		}
		else if (card_evaluation > 10) {
			card_evaluation = 10;
		}

		total = total + card_evaluation;
		if (k == 2) {

			if ((total > 21) && (card_evaluation_choice == 11)) {
				total = total - 10; // ace = 1 instead of == 11
			}
			if (((total < 21) && (card_evaluation_choice == 1)) || ((total > 21) && (card_evaluation_choice == 0))) {
				printf("the sum of your cards is: \"%d\" \n", total);
			}

			if (total < 21) {
				printf("the sum of your cards is: \"%d\" \n", total);
				printf("hit (yes/no)?: ");
				char continue_trying_to_get_to_21[50];
				scanf(" %s", continue_trying_to_get_to_21);
				if (strcmp(continue_trying_to_get_to_21, "no") == 0) {
					printf("the sum of your cards is: \"%d\" \n", total);    // I know it is at the end but decided not to overload the memory
					printf("better luck nex time");
					break;
				}
				else if (strcmp(continue_trying_to_get_to_21, "yes") == 0) {
					int stop = 0;
					while (!stop) {          // !stop meaning NOT_ZERO = 1 MEANING = TRUE BUT WHEN VALUE CHANGES TO 1 THEN NOT 1 = 0 AND CYCLE BREAKS

						card_evaluation = (cards[deck_index] - 1) % 13 + 1;
						deck_index++;

						if ((card_evaluation == 1) && (total + 11 <= 21)) {
							card_evaluation = 11;
						}
						else if ((card_evaluation == 1) && (total + 11 > 21)) {
							card_evaluation = 1;
						}
						else if (card_evaluation > 10) {
							card_evaluation = 10;
						}
						total = total + card_evaluation;

						printf("you received: %s\n", card_names[card_evaluation - 1]);
						printf("the sum of your cards is: \"%d\" \n", total);

						if (total < 21) {
							printf("hit (yes/no)?: ");
							scanf(" %s", continue_trying_to_get_to_21);

							if (strcmp(continue_trying_to_get_to_21, "no") == 0) {
								printf("the sum of your cards is: \"%d\" \n", total); // I know it is at the end but decided not to overload the memory
								stop = 1;
							}
						}
						else {
							stop = 1;
						}
					}
				}
			}

			if (total == 21) {
				printf("\n\nYOU WON!!!\n\n");
			}
			if (total > 21) {
				printf("\nYOU LOST\n\n");
			}

			break;
		}
	}
	return 0;
}
