#include <stdio.h>

//메모리 복사 함수 -> casting을 통해 문법을 벗어난 코드 작성이 가능
void CopyData(void* _Dest, void* _Src, unsigned int _Size) {	//_Src 원본 데이터 주소, _Dest 목적지 주소, _Size 복사하려는 데이터 크기
	/*
	for (int i = 0; i < _Size; i++) {
		*(char*)_Dest = *(char*)_Src;
		_Dest = (char*)_Dest + 1;
		_Src = (char*)_Src + 1;
	}*/
	unsigned char* pDest = (unsigned char*)_Dest;
	unsigned char* pSrc = (unsigned char*)_Src;
	for (int i = 0; i < _Size; i++) {
		pDest[i] = pSrc[i];//== *(pDest + i) = *(pSrc + i);
	}
}

short Test() {
	short arrShort[20] = {};

	for (int i = 0; i < 20; i++) {
		arrShort[i] = i + 1;
	}

	int* pInt = (int*)arrShort;
	pInt += 4;

	short* pShort = (short*)pInt;
	return *pShort;			// == return *((short*)pInt);
}

//함수의 반환값 -> 레지스터 메모리에 저장 후 전달됨 (why? 함수 종료되면서 지역변수들의 값은 스택메모리에 저장되었다 사라지기 때문)
//레지스터메모리를 사용하지 않고, 포인터에 저장하고 반환하는 식으로 레지스터 메모리를 아낄 수 있다.
void Add(int _a, int _b, int* _Out) {
	*_Out = _a + _b;
}

int main() {
	//배열
	//연속적인 메모리 공간을 가짐
	int Array[10] = {};
	for (int i = 0; i < 10; i++) {
		Array[i] = 2 * i + 1;
	}
	
	for (int i = 0; i < 10; i++) {
		printf("Arrary[%d] :: %d		*(Array+%d) :: %d\n", i, Array[i], i, *(Array + i));
	}

	int a = -10;
	int b = 0;
	CopyData(&b, &a, sizeof(int));
	printf("%d %d\n", a, b);

	float f1 = -10.5f;
	float f2 = .0f;
	CopyData(&f2, &f1, sizeof(float));
	printf("%f %f\n", f1, f2);

	int arr1[5] = { 5,6,7,8,9 };
	int arr2[5] = {};
	CopyData(arr2, arr1, sizeof(arr1));
	for (int i = 0; i < 5; i++) {
		printf("arr1[%d] :: %d		arr2[%d] :: %d\n", i, arr1[i], i, arr2[i]);
	}
	printf("Test :: %d\n", Test());

	int c = 0;
	Add(5, 10, &c);
	printf("5 + 10 :: %d\n", c);
	return 0;
}