#include <stdio.h>
#include <iostream>

int Global = 0;				//전역 변수

int* TestFunc() {
	static int iStatic = 0;	//정적 변수 - 데이터 영역 메모리 사용
	printf("iStatic :: %d\n", iStatic);
	return &iStatic;
}

int main() {
	//포인터
	int i = 0;
	//포인터 변수
	// 1. 크기가 플렛폼 크기를 따라감. x64 기준 8바이트, x86(32비트) 기준 4바이트
	// 2. 정수 표현체계를 따름
	// 3. 주소를 저장하는 변수
	int* p = nullptr;		//주소값이 0 == null 포인터 == nullptr

	p = &i;
	i = 5;
	*p = 30;
	printf("i :: %d		p :: %llx		*p :: %d		p size :: %d\n", i, p, *p, sizeof(p));

	int* pStatic = nullptr;
	pStatic = TestFunc();		//포인터를 사용하면 정적 변수의 값을 외부에서 수정할 수 있다. (정적 변수도 데이터 영역을 사용하기 때문)
	*pStatic = 1000;
	printf("iStatic :: %d		pStatic :: %llx\n", *pStatic, pStatic);
	TestFunc();
	
	return 0;
}