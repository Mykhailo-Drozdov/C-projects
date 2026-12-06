#define CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>

struct SmartDevice {
	char name[20];
	int PowerStatus; // 1 on 0 off
};

int main(void) {
	struct SmartDevice Device[3] = {
		{ "samsung" , 1 },
		{ "iphone" , 0 },
		{ "xaomi" , 1 }

	};
	int how_long = sizeof(Device) / sizeof(Device[0]);
	for (int i = 0; i < how_long; i++) {
		printf("%d device: \ndevices name: %s\npowerstatus: %d\n\n",
			i + 1, Device[i].name, Device[i].PowerStatus);

	}
}