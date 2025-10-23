//iostream 의 입,출력을 클래스의 연산자 오버로딩으로 사용자 지정 구현하기

#include <iostream>
#include <stdio.h>

//using namespace std;
using std::cout;		//일부 항목만 std에서 사용
using std::cin;
using std::endl;

class MyCout {

public:
	MyCout& operator << (int _i) {		//연산자 오버로딩
		printf("%d ", _i);
		return *this;
	}
	MyCout& operator << (void(*_pFunc)(void)) {		//함수 포인터를 인자로 받는 멤버함수
		_pFunc();
		return *this;
	}
};
class MyCin {

public:
	void operator >> (int& _Data) {
		scanf_s("%d", &_Data);
	}
};

MyCout mcout;
MyCin mcin;

void ENDL() {
	printf("엔드함수호출\n");
}

int main() {
	
	//std::cout;		//클래스 변수
	//std::cin;			//클래스 변수
	/*
	cout << "안녕하세요" << endl;
	int a = 0;
	cin >> a;
	cout << a << endl;*/

	void(*pFunc)(void);	//반환타입, 인자가 모두 void인 함수의 주소만 받을 수 있는 함수 포인터 변수 선언
	pFunc = ENDL;
	int a = 0;
	mcin >> a;
	mcout << a << 30 << pFunc;		//ENDL; 해도 됨
	return 0;
}