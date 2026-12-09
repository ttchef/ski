
#include <stdio.h>

int main(int argc, char **argv) {
	printf("Hello from preprocess: %s\n", GEN_DIR);
	printf("Args:\n");
	for (int i = 0; i < argc; i++) {
		printf("%d: %s\n", i, argv[i]);
	}
}
