//클래스를 이용한 동적배열 구현
//배열 인덱싱 같은 연산자를 동적배열 클래스의 멤버 함수에 오버로딩하기

#include <stdio.h>
#include "CArray.h"

int main() {
	CArray arr;
	for (int i = 0; i < 10; i++) {
		arr.push_back(i);
	}
	arr.disPlay();
	printf("%d\n", arr[3]);	//연산자 오버로딩으로 int 반환
	arr[3] = 10;			//연산자 오버로딩으로 int& 반환
	arr.disPlay();
	return 0;
}