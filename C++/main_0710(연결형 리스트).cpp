#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"

int main() {
	List mylist = {};

	for (int i = 0; i < 10; i++) {
		Push_Back(&mylist, i * 10);
	}
	for (int i = 0; i < 10; i++) {
		Push_Front(&mylist, -10 - i * 10);
	}
	disPlay(&mylist);
	Release(&mylist);
	disPlay(&mylist);
	for (int i = 0; i < 10; i++) {
		Push_Front(&mylist, i * 10);
	}
	disPlay(&mylist);
	Release(&mylist);

	//C의 struct
	//C++의 class, struct
	//공통점 : 사용자 정의 자료형
	return 0;
}