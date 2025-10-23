#include <stdio.h>

// 매크로 함수
#define ADD(a, b) a + b

int Add(int a, int b) {
	return a + b;
}

int Add(float a, float b) {
	return a + b;
}

int Add(int a) {
	return a;
}
//인자의 데이터 타입, 인자의 개수 등이 다를 경우, 같은 이름의 함수도 중복 선언이 가능함. (함수 오버로딩)
//단, 반환형 타입이 다르면 오버로딩(중복선언)이 불가능함.
//cf : 오버 라이딩(클래스 상속) != 오버로딩 구분

int main() {
	int x2 = 0xFFFFFFF0;
	printf("%d %d\n", x2, Add(x2,x2));
	printf("%d\n", Add(1.5f, 1.6f));
	printf("%d\n", ADD(x2, 18));

	// 실제 함수와 동작이 다름, 기계적으로 코드를 바꿔주므로 연산의 우선순위가 함수처럼 고려되지 않음
	printf("%d %d\n", 3 * Add(20, 10), 3 * ADD(20, 10));  // 3 * ADD(20, 10) == 3 * 20 + 10 -> 3*20이 먼저 계산됨
	return 0;
}