#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

struct Player {
	char name[50];
	int age;
	int points;



};
int main(void) {
	struct Player player1;

	strcpy(player1.name, "Jack");
	player1.age = 50;
	player1.points = 100;

	printf("player1 is %d yers old\n", player1.age);


}
