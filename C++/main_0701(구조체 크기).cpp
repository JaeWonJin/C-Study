#include <stdio.h>

//#pragma pack(1) // -> 메모리 정렬 단위(시작 주소)를 1바이트 단위로 설정, 이경우 My와 My2의 데이터 크기가 같아짐

//구조체 크기
//구조체 메모리 : 1. 가장 큰 멤버의 자료형을 기준으로 메모리를 정렬함. 가장 큰 자료형의 배수로 그 크기가 결정됨
//2. 각 멤버들의 시작 주소가 멤버의 자료형의 배수에서 시작하기 때문에, 자료형의 순서에 따라 크기가 달라질 수도 있음.
struct My {
	int i;
	short s;
	char c1;
	char c2;
};
// iiii l ss c c l -> 8바이트

struct My2 {
	int i;
	char c1;
	short s;
	char c2;
};
// iiii l c x ss l c2 xxx ㅣ -> 12바이트

//구조체 전방선언
struct NewType;

int main() {
	printf("%lld %lld\n", sizeof(My), sizeof(My2));

	//NewType type = {};		//자료형의 크기를 몰라서 linking이 불가능
	NewType* type;				//포인터 변수로 선언해야 전방선언 사용가능

	return 0;
}

//구조체 전방선언
struct NewType {
	float f[2];
};