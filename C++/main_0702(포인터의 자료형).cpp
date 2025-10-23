#include <stdio.h>

struct MyDataType {
	int i;
	float f;

};

int main() {
	//포인터와 자료형
	//포인터 변수는 정수값만 받는다.
	//포인터 변수의 자료형과 같은 변수의 주소만 포인터 변수에 담을 수 있다. 
	//why? 포인터 변수에서 역참조할시 몇바이트를 읽어야 하는지 미리 지정해 주는 형태이기 때문이다. 
	//int* 포인터변수 : 주소 역참조시 시작 위치에서 4바이트를 읽음
	//why2? 같은 메모리공간이어도 데이터를 해석하는 방식이 다르므로 int*, float* 포인터 변수는 구분된다.
	//위와 같은 이유로 포인터변수를 선언할 때 입력된 주소가 어떤 자료형으로 해석될지 미리 정해줘야 한다.
	int* p = nullptr;
	int num = 50;
	p = &num;
	
	short s = 10;
	short* pShort = &s;
	//p = &s -> 컴파일 오류, pShort = &num -> 컴파일 오류
	
	//void 포인터 : 자료형 상관없이 주소만 받겠다는 의미로 선언
	void* pVoid = nullptr;
	pVoid = &s;
	printf("*pVoid == s :: %d\n", *(short*)pVoid);
	printf("pVoid + 0 :: %llx		pVoid + 1 :: %llx\n", (short*)pVoid, (short*)pVoid + 1);
	pVoid = &num;
	printf("*pVoid == num :: %d\n", *(int*)pVoid);
	printf("pVoid + 0 :: %llx		pVoid + 1 :: %llx\n", (int*)pVoid, (int*)pVoid + 1);

	//int* pIntPtr = pVoid; -> void 포인터는 주소가 참조할 자료형이 정해지지 않았기 때문에 컴파일 에러가 나옴
	int* pIntPtr = (int*)pVoid;		//void 포인터를 다른 자료형 포인터 변수에 넣어주려면 void 포인터를 해석할 자료형을 명시해 줘야함
	printf("pIntPtr :: %llx		*pIntPtr :: %d\n", pIntPtr, *pIntPtr);

	//포인터와 구조체
	MyDataType data = {};
	MyDataType* pData = &data;
	pData->f = 10.f;		// == (*pData).f = 10.f == data.f = 10.f
	pData->i = 10;			// == (*pData).i = 10 == data.i = 10

	//포인터와 배열
	{
		int* pInt = nullptr;
		pInt += 1;	// pInt = 4가 됨. sizeof(int) = 4만큼 늘어남
		void* pVoid = nullptr;
		//pVoid += 1; -> 컴파일 에러 (자료형을 명시하지 않았기 때문에 증가할 단위를 모르므로 주소연산이 안됨)
		pVoid = (int*)pVoid + 1;	//void 포인터도 자료형 명시해주면 주소연산 가능
	}
	return 0;
}