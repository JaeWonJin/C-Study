#include <stdio.h>
#include <stdlib.h>

//메모리 영역
//1. 스택 영역 : (함수, 지역변수) 호출 후 사라짐
//2. 데이터 영역 : (프로세스 시작시, 프로세스 종료시), 전역변수, 정적변수, 외부변수
//3. ROM (read only memory)
//	- 전역변수 초기화 데이터, 문자열 데이터, 코드 - 명령어에 대한 초기 데이터들
//4. 힙(Heap) 영역
//	- 동적할당으로 사용 가능 : 메모리가 '필요할 때' 생성되었다 '필요없을 때' 해제됨

typedef int MYINT;	// == #define MYINT int


int main() {
	int N = 100;
	
	size_t size = 0;		//F12 눌러서 해당코드 쓰여진 위치로 이동 ( == unsigned __int64 )
	time_t time = 0;
	
	//동적할당
	//malloc() -> void* malloc(size_t _Size) size_t를 인자로 받고 void 포인터를 반환하는 함수
	//void 포인터를 반환하는 이유 : 어떤 주소도 받을 수 있는 자료형, 특정 자료형이 반환돼서 오사용되는것을 방지하기위함 
	//(어떤 자료형을 동적할당 할지 모르기 때문)
	int* pArr = (int*)malloc(sizeof(int) * N);

	// 1. 힙 메모리 영역에 할당하지 않은 곳까지 접근, 데이터를 사용 가능
	// 2. 할당한 힙 영역에 대한 반환이 이루어지지 않음(메모리 해제가 자동으로 되지 않음)
	//	- 메모리 누수 -> 프로세스 종료 후에도 계속 힙 영역에 남아 있기 때문에 문제 발생
	//pArr[N] = 30; -> free 하는 과정에서 할당하지 않은 곳까지 접근한 것을 확인함 
	// : heap corruption error (힙 손상 : 할당하지 않은 공간에 데이터를 기록한 경우)
	
	free(pArr);
	return 0;
}