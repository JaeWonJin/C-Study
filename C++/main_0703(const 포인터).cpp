#include <stdio.h>

struct NewDataType {
	long long arr[500];
};

//규모가 큰 데이터를 복사해야 할 상황이 올 때, 포인터를 이용해 그 비용을 절감한다.
//단, 포인터 접근해서 안에 있는 값을 수정 가능하다. -> 수정 불가능하게 하기 인자 앞에 const를 붙임 ( 가르키는 곳을 수정할 수 없게 함)
void OutputData(const NewDataType* _DataAddr) {	
	for (int i = 0; i < 500; i++) {
		printf("%lld\n", _DataAddr->arr[i]);
		//_DataAddr->arr[i] = 30; -> 수정 못함(컴파일 에러)
	}
	NewDataType* pData = (NewDataType*)_DataAddr;		//강제 casting으로 일반 포인터로 변경해서 가르키는 곳의 값을 변경할 순 있음
}

int main() {
	//const 키워드 ( constant = 상수)
	//r-value 상수
	//l-value 변수
	//최초 한번만 값을 세팅하고, 변경되지 않길 바라는 경우 선언
	//const가 붙은 변수 = 상수, 초기화 시점에 값을 한번만 세팅가능
	const int data = 10;	//volatile const int data = 10;로 선언시, 컴파일 단계에서 rvalue로 변환되지 않음 - 레지스터 메모리에 저장(휘발성)	

	//const + 포인터
	//int* pInt = &data; -> 컴파일 에러 why? : 포인터 변수에 상수의 주소를 담는다면, 참조를 통해 수정이 가능하므로 컴파일러에서 오류로 처리
	int* pInt = (int*)&data;
	*pInt = 200;		// 강제 casting으로 const의 주소를 참조해 const라도 수정할 수 있음
	printf("data :: %d		*pInt :: %d\n", data, *pInt);		//data의 출력이 초기 선언한 10으로 나옴. why? printf에서 참조하는 값이 다르기 때문.
	printf("data addr :: %p		pint :: %p\n", &data, pInt);	//컴파일러의 최적화를 위해 컴파일 단계에서 코드의 데이터가 모두 처음 선언한 값으로 변환됨.
	printf("data * 5 :: %d\n", data * 5);						//즉 data*5가 아닌 10*5로 컴파일러가 컴파일 단계에서 해석함

	const int a = 1000;
	const int* pa = &a;		//const 포인터에는 const의 주소를 강제 casting없이 바로 담을 수 있다.

	int Num = 1000;
	// 1. const *
	// 포인터의 기능을 상수화
	// 가리키는 값을 수정 못하게 막음 - *IntcPtr의 값 변경X
	// 다른 변수의 주소로 변경 가능
	const int* IntcPtr = nullptr;
	IntcPtr = &Num;

	// 2. * const
	// 포인터 변수가 상수화
	// 변수명 자체를 상수화 - IntPtrc의 값 변경X
	// 가르키는 주소의 값을 변경 가능
	int* const IntPtrc = (int*) & Num;
	*IntPtrc = 300;
	printf("Num :: %d\n", Num);

	// 3. const * const
	// 포인터 기능, 포인터 변수를 모두 상수화
	// 처음에 한번만 주소값 초기화, 받을 주소에 접근 후 수정불가
	const int* const IntcPtrc = &Num;
	//*IntcPtrc = 400; -> 컴파일 불가

	NewDataType d;
	OutputData(&d);
}