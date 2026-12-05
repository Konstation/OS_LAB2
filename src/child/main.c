#include <stdio.h>
#include <stdlib.h>


int main(void) {

	char cin[1024];
	while (fgets(cin, sizeof(cin), stdin)) {
		char* p = cin;
		char* end;
		long value;
		float result = 0.0f;
		int count = 0;

		while (1) {
			value = strtol(p, &end, 10);
			if (end == p) break;
			p = end;

			if (count == 0) {
				result = (float)value;
			} else {
				if (value == 0) {
					printf("Child: error of division zero\n");
					fflush(stdout);
					return 2;
				}
				result /= (float)value;
			}
			count++;
		}

		if (count >= 2) {
			printf("%f\n", result);
		}
	}

	return 0;
}
