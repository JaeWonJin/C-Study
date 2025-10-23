#include <stdlib.h>
#include <stdio.h>

// alt + shift + 드래그 : 열 단위 드래그
// ctrl + k + c : 전체 주석처리, ctrl + k + u : 주석 해제 단축키
/*
열거형 - 4바이트, 정수형
int와의 차이점? : 선언된 열거형 안의 값들만 대입할 수 있음. 정수 대입 불가능.
#define 전처리와 int변수를 사용할 경우, 상정 이외의 값이 들어갈 수도 있지만,
열거형 변수를 사용할 경우 상정 이외의 값이 들어가는 것을 방지할 수 있다.
*/
enum STATUS {
	IDLE,
	MOVE,
	DASH,
	ATTACK,
	DODGE,
	JUMP,
};

enum MONSTER_STATE {
	IDLE,
	MOVE,
};

int main() {
	STATUS type = STATUS :: IDLE;	// 다른 열거형 변수 있고, 같은 인자 사용시 캐스팅 필요
	type = STATUS::MOVE;
	type = DASH;

	//type = 20; //컴파일 에러

	switch (type) {
	case STATUS::IDLE:
		printf("평소 상태\n");
		break;
	case STATUS::MOVE:
		printf("이동 상태\n");
		break;
	case STATUS::DASH:
		printf("가속 상태\n");
	}
	printf("%d\n", type);

	switch (3) {
	case 1:
		break;
	case 2:
	case 3:
	case 4:
		printf("케이스234");
		break;
	default:
		break;
	}

	return 0;
}