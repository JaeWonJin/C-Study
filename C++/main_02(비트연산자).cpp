//main_01 - 속성 - 빌드에서 제외
#include <stdio.h>

//전처리기 - 컴파일 이전에 수행되는 코드
#define ATT_UP 0x1		//1
#define DEF_UP 0x2		//2
#define DEX_UP 0x4		//4
#define AGI_UP 0x8		//8
#define FIRED 0x10		//16
#define ICED 0x20		//32
#define POISION 0x40	//64
#define BLEED 0x80		//128

#define HOLLY (ATT_UP | DEF_UP | DEF_UP) // 0x7

int main() {
	//비트 연산자
	/*
	<<, >>(비트 쉬프트) 정수 타입 데이터에만 사용할 수 있는 연산자.
	1 << 4; // 0b1 -> 0b10000 = 16
	10 << 1; // 0b1010 -> 0b10100 = 20
	n<<m == n * 2의 m승
	n>>m == n / 2의 m승

	&(곱), |(합), ^(xor), ~(비트반전)

	*/
	char c = -8;
	c >>= 1;		// c = -4

	unsigned c1 = 10;	//0b1010
	unsigned c2 = 15;	//0b1111
	
	unsigned c3 = c1 & c2;	//c3 = 10 둘다 1일때 1
	c3 = c1 | c2;			//c3 = 15 둘중 하나라도 1이면 1
	c3 = c1 ^ c2;			//c3 = 5 같으면 0, 다르면 1 만약 a ^ b == 0 일경우, a == b와 의미가 같다. (모든 비트의 값이 서로 같음)

	c3 = ~c3;				//c3 = 0b11111010 = 250

	unsigned State = 0;		//32개의 비트 -> 32개의 참/거짓 상태 표현가능
	if (State & (1 << 26)) { // 27번째 비트가 켜져 있는지 체크하는 조건

	}
	State |= (1 << 26);		// 27번째 비트를 켜주기
	State &= ~(1 << 26);	// 27번째 비트를 꺼주기

	State |= ATT_UP;
	State |= ICED;

	if (State & ICED) {
		
	}

	State &= ~ICED;
	//반복문


	return 0;
}