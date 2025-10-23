//Ctrl + Shift + A : 새항목 -> main.cpp 생성
#include <stdio.h>

int main() {
	/*
	정수 자료형
	bool(1)
	char(1)
	short(2)
	int(4)
	long(4)
	long long(8)

	실수 자료형
	float(4)
	double(8)

	unsigned :: 입력된 데이터를 모두 양수로 해석
	*/
	unsigned char c = 255;
	/*
	맨 앞의 비트(MSB)는 부호를 판별할때 사용 ( 1 :: 음수, 0 :: 양수 , unsigned가 붙은 경우 무시 )
	데이터의 모든 비트가 1 -> "-1"
	음수의 경우 모든 비트를 반전시키고 +1을 더한 값이 절대값이 됨 ex : -1 == 0b11111111, -2 == 0b11111110	
	*/

	/*
	연산자
	증감연산 :: ++, --
	*/
	int i = 0;
	++i;
	char c1 = 0, c2 = 20, c3 = 30;
	c1 = c2 + (++c3);		//51
	//c1 = c2 + (c3++);		//50
	/*
	사칙연산 :: +, -, *, /
	*/

	short s1 = 10, s2 = 20;
	short s3 = s1 * s2;
	s1 *= 5; //s1 = s1 * 5;
	s3 = 10 % 3;
	/*
	비교 연산자 : ==, !=, >, <, >=, <=
	논리 연산자 : &&(and), ||(or),
	!(조건) : 참을 거짓으로 변경, 거짓을 참으로 변경
	*/
	int iTrue = !!1412515; // iTrue = 1 (bool 이 아닌 변수에 0이 아닌 숫자를 1로 바꿔서 저장할 때 !! 사용)
	int iTrue2 = (bool)1412515;		// iTrue2 = 1
	bool Result = 10 && 1; // Result = 1
	{
		for (int i = 0; i < 20; i++) {
			bool A = (0 <= i) && (i <= 10);
			bool B = (5 <= i) && (i <= 15);
			printf("%d :: ", i);
			if (A && B) {
				printf("A and B\n");
			}
			else if (A) {
				printf("A and notB\n");
			}
			else if (B) {
				printf("notA and B\n");
			}
			else {
				printf("notA and notB\n");
			}
		}
	}
	/*
	조건문 : 컴퓨터에서 참, 거짓을 구별하는 방법
	거짓 : 모든 비트가 0일 경우
	참 : 거짓을 제외한 나머지 모든 경우( 0 이 아닌 수 )

	*/
	bool b = 0; // bool 자료형 : 참과 거짓을 저장하는 전용 자료형
	char ch = 0;
	b = 100;		// 숫자 1로 바꿔서 저장함
	ch = 100;
	ch = b;			// ch = 1대입
	true;	//1
	false;	//0
	if (b) {
		printf("%d %d\n", b, ch);
	}
	/*
	실수형 자료형의 표현 방식 - 부동소수점 표현(IEEE 표준 방식)
	float의 경우 1개의 부호 비트, 8개의 지수부 비트, 23개의 가수부 비트
	int + float -> int-float변환 후 float + float로 연산
	int x = 0;
	float(x); -> int-float변환

	10 == 0b1010
	10.0f == 0b1.010 * 2^3 -> 0b0/ 10000010 / 0100000 ... (23비트)

	double의 경우 1개의 부호비트, 11개의 지수부 비트, 52개의 가수부 비트
	*/
	float f = 3.14f; // 뒤에 f 붙여줘서 더블 캐스팅 피해주기
	double d = 3.14; // 뒤에 f 붙일경우 (double)3.14f 로 더블 캐스팅 발생

	/*
	비트연산자, 반복문
	*/

	return 0;
}