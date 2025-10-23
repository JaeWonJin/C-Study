//클래스의 생성자 호출, 소멸자 호출
//클래스의 생성자 호출이 동반되는 동적 할당
#include <stdio.h>
#include <stdlib.h>

//C의 struct
//C++의 class, struct
//공통점 : 사용자 정의 자료형
//차이점 : 맴버 함수 사용가능, C++의 struct는 디폴트 접근 지정자가 public, C++의 class는 디폴트 접근 지정자가 private임
//this(객체 자신의 포인터)를 이용해 맴버 함수에서 자신의 맴버 변수에 접근가능

//C의 struct : 데이터 접근 제한이 없음
//C의 struct -> C++의 class로 넘어오며 은닉성, 맴버에 대한 접근레벨 지정 가능해짐

class MyType {
private:			//접근 제한 지정자 :: 맴버 선언시 디폴트로 적용됨 pubilc, private
	//맴버 변수
	int a;
	float b;

public:
	//맴버 함수 -> 자료형 내부에 구현되어있음. 해당 클래스 전용 함수
	//맴버 함수를 호출하려면 객체가 필요함
	void SetInt(int _a) {
		this->a = _a;	//a = _a;
	}
	void SetFloat(float _f) {
		this->b = _f;	//b = _f;
	}
	void disPlay() {
		printf("%p %d %f\n", this, this->a, this->b);
	}

	//생성자(맴버함수), 구현하지 않아도 자동으로 구현됨
	// - 객체가 생성될 때 호출
	MyType(int _a = 0, float _f = 0.f) {
		printf("생성자호출됨 :: %p\n",this);
		this->a = _a;
		this->b = _f;
	}

	//소멸자(맴버함수), 구현하지 않아도 자동으로 구현됨
	// - 객체가 소멸할 때 호출
	~MyType() {
		printf("소멸자호출됨 :: %p\n",this);
		this;
	}

	//문제점? 여러 객체를 동적할당할 때 생성자, 소멸자 등이 자동으로 호출되지 않는 문제가 있음.(어떤 용도로 메모리를 할당받는지 모르기 때문)
	//해결방법? new, delete 등의 C++에 추가된 메모리 동적할당 명령어 사용
	//※주의 :: new 등으로 생성한 포인터를 강제 casting으로 자료형을 바꿔버리고 delete로 해제할 시, 의도와는 다르게 메모리가 해제될 수 있음
};

struct Mystruct {
	int a;
	float b;
};

//전역 함수
void SetInt(Mystruct* _Data, int _a) {
	_Data->a = _a;
}

MyType globalData(10, 10.f);

int main() {
	MyType type(20, 30.f);
	type.disPlay();
	//type.a = 100; -> 클래스의 맴버를 직접수정 불가능, public 필드 내에 맴버 선언해야 직접수정 가능해짐
	type.SetInt(100);
	type.SetFloat(200.f);
	type.disPlay();

	//C에서의 동적 할당. 객체의 생성자가 호출되지 않음
	MyType* pMyType = (MyType*)malloc(sizeof(MyType));
	//C에서의 힙메모리 해제. 객체의 소멸자가 호출되지 않음
	free(pMyType);
	

	//C++에서의 동적할당, 자료형 정보까지 알려줌 -> 생성자까지 호출되게 해줌
	//malloc과는 다르게 타입 강제 캐스팅이 필요없음
	MyType* pMyType1 = new MyType[2];
	pMyType1[0].disPlay();
	//C++에서의 힙메모리 해제, 해제되는 메모리의 자료형을 알려줌 -> 소멸자까지 호출되게 해줌
	delete[] pMyType1;

	//오사용예 : 강제 casting으로 자료형을 바꾸면 delete로 메모리 해제시 소멸자가 호출되지 않는 등 코드가 의도대로 동작하지 않을 수 있음.
	//int* pInt = (int*) new MyType;
	//delete pInt;

	Mystruct st1 = {};
	SetInt(&st1, 150);
	return 0;
}