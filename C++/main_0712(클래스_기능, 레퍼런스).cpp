//클래스의 생성자 호출이 동반되는 동적 할당
//레퍼런스 변수의 사용방법
#include <stdlib.h>
#include <stdio.h>


class MyClass {
private:
	int m_i;
	float m_f;
	const short m_s;

public:
	void SetInt(int _i) {
		this->m_i = _i;
	}
	void SetFloat(float _f) {
		this->m_f = _f;
	}

	int GetInt() {
		return this->m_i;
	}
	float GetFloat() {
		return this->m_f;
	}
	short GetShort() {
		return this->m_s;
	}
	//기본(Default) 생성자 - 생성자가 하나도 작성되어있지 않으면 자동으로 구현됨
	//기본생성자가 아니더라도 생성자가 1개라도 구현되어있으면, 컴파일러는 기본 생성자를 만들어주지 않는다.
	MyClass() : m_s(0) {		//const 제외하고 이니셜라이저 없어도 됨
		printf("생성자 호출3: %p\t%d\t%f\t%d\n", this, this->m_i, this->m_f, this->m_s);
	}
	MyClass(int _i, float _f) 
		: m_i(0), 
		m_f(0.f), 
		m_s(100){		//이니셜라이저
		//초기화 - 처음 선언할때 값을 채워넣는 것 / 대입 - 선언 이후 값을 변경하는 것
		this->m_i = _i;		//대입
		this->m_f = _f;		//대입
		//this->m_s = 20;	이 시점에서는 초기화가 아닌 대입이므로 컴파일 불가. 상수는 이니셜라이저로만 초기화 가능하다
		printf("생성자 호출1 : %p\t%d\t%f\t%d\n", this, this->m_i, this->m_f, this->m_s);
	}
	//생성자 오버로딩
	MyClass(int _i, float _f, short _s) 
		: m_i(_i),
		m_f(_f),
		m_s(_s){
		printf("생성자 호출2 : %p\t%d\t%f\t%d\n", this, this->m_i, this->m_f, this->m_s);
	}
	~MyClass() {
		printf("소멸자 호출 : %p\n", this);
	}
};

void SetData(int* _Data) {
	*_Data = 300;
}

void SetData(int& _Data) {
	_Data = 500;
}

int main() {
	MyClass my(30, 10.0f);
	MyClass my1(100, 200.f, 300);
	//MyClass my3(); -> 기본 선언은 괄호를 사용하지 않는다. 해당 코드는 컴파일러가 MyClass를 반환하는 함수의 전방 선언으로 인식함
	MyClass my2;	//클래스 기본 선언 - 기본 생성자 호출

	MyClass* pMy = new MyClass[3];
	delete[] pMy;

	//C++
	//레퍼런스? (참조)
	int value = 0;

	int* pInt = &value;
	*pInt = 100;	//value = 100

	int& ref = value;		//int 레퍼런스 변수
	ref = 200;		//value = 200

	SetData(&value);	//포인터 변수를 인자로 받음
	SetData(value);		//레퍼런스 변수를 인자로 받음
	printf("%d\n", value);

	return 0;
}