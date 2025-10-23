#include <stdio.h>

int main() {
	//반복문
	{
		//while문
		int i = 0;
		while (i < 10) {	//while 조건이 참인 동안 반복문을 수행
			printf("while문 i :: %d\n", i);
			i++;
		}
	}

	{
		int i;
		//for문
		//첫번째 영역 : 1번만 실행, 주로 변수의 초기화
		//두번째 영역 : 참, 거짓에 따른 반복문 수행여부 체크
		//세번째 영역 : 반복문 수행될 때마다 한번씩 동작하는 영역
		for (i = 0; i < 10; i++) {
			printf("for문 i :: %d\n", i);
		}
	}

	{
		const int H = 19;
		const int W = H * 2 + 1;
		//삼각형
		for (int j = 0; j < H; j++) {
			int k = 0;
			for (int i = 0; i < W ; i++) {
				if (i < H - j - 1) {
					printf(" ");
				}
				else if (i < H + j ) {
					if (k % 2 == 0) {
						printf("*");
					}
					else {
						printf(" ");
					}
					k++;
				}
				else {
					break;
				}
			}
			printf("\n");
		}
		printf("\n");
		//역순
		for (int j = 0; j < H; j++) {
			for (int i = 0; i < H - j; i++) {
				printf("*");
			}
			printf("\n");
		}
	}
	return 0;
}