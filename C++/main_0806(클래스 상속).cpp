#include <iostream>
using std::cout;
using std::cin;
using std::endl;

#include "CArray.h"

//클래스 상속
// 1. 코드 재사용성을 올릴 수 있다.
// 2. 다형성 : 하나의 타입으로 여러 특징을 가질 수 있게 함
// 3. 추상화 : 
//		- 특정 부모 클래스로부터 파생되는 자식 클래스들이 구현해야 하는 함수들을 강제(제시)할 수 있다.(인터페이스 역할)
//		- 부모 클래스를 추상화 시켜서 실제 사용할 수 없게 만듦

//초기화 방향 부모 -> 자식
//소멸자 호출 방향 자식 -> 부모

class Parent {
//상속에서 사용하는 접근 제한 지정자
//상속받은 클래스에서 접근 가능하다. 이외에는 private과 동일하게 외부에서 접근 불가
protected:
	int m_P;
	int* m_Data;

public:
	Parent() : m_P(0), m_Data(nullptr) {
		m_Data = new int[100];
	}
	Parent(int _Data) : m_P(_Data) {
		m_Data = new int[100];
	}
	~Parent() {
		delete[] m_Data;
		cout << "부모 소멸자" << endl;
	}

	void Output() {
		cout << "Parent Output" << endl;
		cout << "Parent Membet m_P :: " << this->m_P << endl;
	}
	void SetParent(int _Data) {
		this->m_P = _Data;
	}
	//순수 가상 함수 - 상속받은 자식 클래스에서 구체적으로 구현하지 않으면 자식 클래스도 추상 클래스가 되어버림
	//virtual void Test() = 0;		//해당 선언으로 Parent가 추상 클래스(Abstract Class) 가 되어버림
};

//Child 클래스가 Parent 클래스를 상속받겠다는 선언
class Child : public Parent {
private:
	int m_C;
	float* m_FloatData;

public:
	//기본 생성자에 부모의 기본 생성자도 같이 호출하는것이 생략되어있음.
	Child() : m_C(0), m_FloatData(nullptr), Parent() {		// 순서를 바꿔도 부모의 클래스가 먼저 초기화된다. Parent()초기화 -> m_C초기화
		//부모 영역이 먼저 설계/초기화가 된 후, 자식 클래스의 설계/초기화는 나중에 발생한다. (초기화 발생 순서 부모 -> 자식)
		m_P = 100;					//부모클래스의 멤버변수 대입 가능, 그러나 고유 멤버변수의 초기화는 해당 클래스에서만 가능하다.
		m_FloatData = new float[1000];
	}
	Child(int _C, int _P) : Parent(_P), m_C(_C), m_FloatData(nullptr) {
		m_FloatData = new float[1000];
	}
	~Child() {
		delete[] m_FloatData;
		cout << "자식 소멸자" << endl;
		//Parent::~Parent();				//작성하지 않아도 자동으로 부모쪽 소멸자 호출됨 (소멸 순서 자식 -> 부모), 작성시 컴파일 오류
	}
	void Test() {

	}
	//오버라이딩
	void Output() {
		cout << "Child Output" << endl;
		cout << "Parent Member m_P :: " << this->m_P << endl;
		cout << "Child Member m_C :: " << this->m_C << endl;
	}
};

// Parent Class : pppp 4byte
// Child Class : ppppcccc 8byte


int main() {
	Parent p(1000);
	Child c;
	
	//오버라이딩 : 부모쪽에 있는 기능을 상속받은 자식쪽 클래스에서 재정의해서 사용(일부 변형)하고 싶을때 사용
	//함수 오버로딩과의 차이? : 두 함수가 다르다고 추론할 수 있는 인자, 반환형 등의 차이가 있으나 오버라이딩은 같은 형식의 함수도 가능
	//
	p.Output();
	c.Output();
	c.Parent::Output();			//자식클래스에서 부모쪽 함수도 사용가능


	//추상 클래스 : 실제 사용할 수 없는 클래스, 오로지 자식 클래스에게 상속시켜주기 위한 클래스 ( 모든 부모 클래스가 추상 클래스인건 아니다 )
	// 1. 객체 생성이 불가능함
	// 2. 구체적인 객체로 만들 목적이 아닌, 자식클래스들에게 상속시킬 목적으로 만들어진 클래스

	
	//상속 구조 + 포인터
	Parent* pParent = &p;
	Child* pChild = &c;

	//pParent = &c;		//가능		parent포인터로 접근 가능한 멤버함수들이 child에 포함되는 개념이므로
	//pChild = &p;		//불가능	child 포인터로 parent 이외의 child의 고유 멤버함수 호출이 안되므로
	//기본 클래스 포인터는 파생 클래스 객체를 안전하게 가리킬 수 있지만, 파생 클래스 포인터는 기본 클래스 이외의 멤버를 가리킬 수 있어 안전하지 않다.
	//그러나 포인터의 + 연산을 하면 오프셋의 이동이 주소로 받는 객체의 크기와 다르게 이동할 수 있음 (ex : 배열로서 사용할 경우 문제가 생길 수 있음)
	
	//다형성 : 한가지 타입으로 다양한 형태를 나타낼 수 있음
	CArray<Parent*> myarr;
	myarr.push_back(&p);
	myarr.push_back(&c);
	Child* pC = (Child*) myarr[1];		// down casting을 통해 실제로 child인 경우 child포인터로 child객체의 모든 멤버에 접근 가능하게 해주기
	pC->Output();

	//dynamic casting : down casting을 안전하게 해주기?

	return 0;
}