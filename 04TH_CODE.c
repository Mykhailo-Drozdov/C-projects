#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
	
	printf("RULES:\n\nif your lenght does not matches the lenght of the word you will be warned\n");
	printf("if you get at least 1 letter right you will be notified\n");
	printf("if your letter is part of the word but misplaced, you receive notification about it\n");
	printf("if none of the letters were mentioned ,than all of them aint part of the word\n\n\n");

	const char* word_list[] = {"time", "year", "work", "life", "hand", "part", "case", "week", "home", "room",
	"area", "fact", "book", "word", "side", "kind", "head", "hour", "game", "line",
	"city", "name", "team", "idea", "body", "back", "face", "door", "girl", "food",
	"foot", "plan", "care", "mind", "land", "love", "view", "road", "form", "rate",
	"bank", "wife", "skin", "fire", "step", "baby", "type", "cost", "card", "park",
	"data", "fish", "post", "bird", "tree", "wind", "ship", "star", "rock", "math",
	"wall", "hill", "ring", "king", "farm", "hall", "seat", "size", "meat", "milk",
	"film", "song", "page", "test", "risk", "loss", "term", "cash", "gold", "club",
	"unit", "desk", "gate", "shop", "boat", "port", "camp", "roof", "rain", "snow",
	"moon", "dirt", "dust", "iron", "wood", "coal", "lake", "wave", "note", "text" };
	int word_count = sizeof(word_list) / sizeof(word_list[0]);
	srand(time(NULL));
	int index = rand() % word_count;
	char word_to_guess[500];
	strcpy(word_to_guess, word_list[index]);



    char copy_of_word_to_guess[500];
	strcpy(copy_of_word_to_guess, word_to_guess);
	printf("try to guess the word with the lenght of %d letters: ", (int)strlen(word_to_guess));
	

	char users_guess[500];
	while (1) {

		scanf(" %39s", users_guess);
		if (strcmp(users_guess, copy_of_word_to_guess) == 0) {                             //copy wont be edited and will stay unchangeable
			printf("\n\nyou guessed the word \"%s\" right\n\n", copy_of_word_to_guess);
			break;
		}
		else {
			if (strlen(users_guess) == strlen(copy_of_word_to_guess)) {
				strcpy(word_to_guess, copy_of_word_to_guess);

				// СОХРАНЯЕМ ДЛИНУ В ПЕРЕМЕННУЮ, чтобы она не менялась от звездочек!
				int word_len = strlen(word_to_guess);

				for (int i = 0; i < word_len; i++) {
					if (users_guess[i] == word_to_guess[i]) {
						printf("\nTHE %d LETTER \"%c\" IS IN THE RIGHT PLACE\n", i + 1, users_guess[i]);
						word_to_guess[i] = '*';
						users_guess[i] = '$';
					}
				}

				for (int j = 0; j < word_len; j++) {
					if (users_guess[j] != word_to_guess[j]) {
						for (int k = 0; k < word_len; k++) {
							if (users_guess[j] == word_to_guess[k]) {
								printf("\nTHE LETTER \"%c\" IS IN THERE, BUT NOT IN THE RIGHT PLACE\n", users_guess[j]);
								word_to_guess[k] = '@';
								break;
							}
						}
					}
				}
			}
			else {
				printf("WRONG LENGHTS, THE WORD SHOULD CONTAIN %d LETTERS\n", (int)strlen(copy_of_word_to_guess)); //// only to check whether its the right or not
			}
		}

		printf("try another guess: ");
	}
}
