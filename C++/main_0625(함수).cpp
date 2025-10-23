#include <stdio.h>

//F9 : 중단점 생성 및 제거
//F5 : 다음 중단점 까지 실행
//F10 : 프로시저 단위로 실행
//F11 : 한 단계(동작의 최소단위)씩 실행, 순차적으로 코드가 실행되는 위치 보여줌
//Code -> compile(obj) -> Linking(exe)

//함수
//변환타입, 함수 이름, 함수 인자
int Add(int, int);	//전방선언

//함수가 사용하는 메모리 영역 : 스택 메모리
//메모리가 호출된 함수의 순서대로 생겼다가, 역순으로 메모리가 해제됨 ex : main - Add - Add해제 - TestFunction - TestFunction해제 - main해제


// 스택 - 선입 후출(후입 선출) ex : 접시쌓기
// 큐 - 선입 선출(후입 후출) ex : 줄서기

//void
void TestFunction(void) {
	for (int i = 0; i < 10; i++) {
		printf("*");
		if (i >= 5) {
			return;
		}
	}
}

int main() {
	printf("%d\n", Add(2, 3));
	TestFunction();
	return 0;
}

int Add(int a, int b) {
	return a + b;
}