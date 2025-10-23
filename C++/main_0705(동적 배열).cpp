#include <stdio.h>
#include <stdlib.h>
#include "Array.h"

int main() {
	//동적할당
	Array arr;
	Init(&arr);
	Resize(&arr, 10);			//처음에 크기 지정해줘서 할당-재할당 불필요한 연산 방지하기
	SetData(&arr, 0, 30);
	for (int i = 0; i < 10; i++) {
		push(&arr, i);
	}
	disPlay(&arr);
	//Reserve(&arr, 4);		코드 중단됨
	Release(&arr);
	return 0;
}