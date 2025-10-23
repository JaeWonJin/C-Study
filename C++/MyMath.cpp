#include <stdio.h>

static int g_Static = 200;
extern int RealGlobalValue;

int Pow(int _Num, int _Squared) {
	int ret = _Num;

	for (int i = 0; i < _Squared - 1; i++) {
		ret *= _Num;
	}
	printf("g_Static in mymath :: %d\n", g_Static);
	printf("RealGlobal in mymath :: %d\n", RealGlobalValue);
	return ret;
}

int Add(int a, int b) {
	return a + b;
}

int Sub(int a, int b) {
	return a - b;
}