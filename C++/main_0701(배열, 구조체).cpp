#include <stdio.h>

// 배열


// 구조체
struct MyDataType {
	int i;
	float f;
	short sArr[5];
	MyDataType* next;
};

int main() {
	//배열(Array)
	//메모리가 연속적인 주소값을 가진다.
	int iArr[10] = {1, 2};		//안적은 부분은 0으로 초기화
	iArr[2] = 3;
	for (int i = 0; i < 10; i++) {
		printf("val : %d addr : %p %llx\n", iArr[i], iArr + i, &iArr[i]);
	}

	//구조체
	// User Define DataType (사용자 정의 자료형)
	MyDataType data1 = { 10, 2.4f };
	MyDataType data2 = { 20, 4.5f };
	MyDataType data3 = { 30, 1.2f };
	printf("%llx %llx\n", data1, &data1);
	MyDataType* head = &data1;
	data1.next = &data2;
	data2.next = &data3;

	MyDataType arrData[10] = {};
	arrData[0].i = 1;
	arrData[0].f = 1.f;
	//arrData[0].sArr[2] = 3;

	MyDataType* node = head;
	while (node) {
		printf("%d %f\n", node->i, node->f);
		node = node->next;
	}

	printf("%d \n", sizeof(data1));
	//구조체의 크기?
	return 0;
}