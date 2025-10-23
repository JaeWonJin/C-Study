#include <stdio.h>

int g_Global = 0;

//이름 중복문제 해결
namespace MY_SPACE {
	int g_Global = 0;		//전역변수와 같은 이름이지만 다르게 사용 가능

	int Add(int a, int b) {
		return a + b;
	}
}

//using namespace MY_SPACE; MY_SPACE::를 붙이지 않아도 사용가능. 대신 같은이름의 변수,함수의 재정의 문제로 컴파일 오류
using MY_SPACE::Add;			//특정 항목만 MY_SPACE:: 붙이지 않아도 사용가능하게 만듦

int main() {
	g_Global = 1;
	MY_SPACE::g_Global = 2;
	printf("%d %d %d\n", g_Global, MY_SPACE::g_Global, MY_SPACE::Add(5,10));
	return 0;
}