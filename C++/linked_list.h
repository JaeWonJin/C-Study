#pragma once
/*
연결형 리스트
- 데이터를 중간에 삽입하거나 삭제하는 경우 가장 빠름. O(1)
- 인덱싱 접근시 O(n)의 시간복잡도

동적 배열
- 데이터를 중간에 삽입하거나 삭제할 때 O(n)의 시간복잡도를 가짐
- 입력한 데이터를 인덱스로 접근할 때 가장 빠름. O(1)

데이터의 추가, 제거가 잦은 데이터 여러개를 관리하려면 연결리스트를, 인덱싱 접근을 빠르게 하고 싶으면 동적 배열을 사용

입력한 데이터를 탐색시 연결리스트, 동적배열 모두 O(n)의 시간복잡도
why? 리스트, 동적배열 모두 순차탐색을 하기 때문
-> 이진탐색트리(O(logN)), 해시 테이블(O(1)) 등을 사용
*/
struct Node {
	int Data;
	Node* pNext;
};

struct List {
	Node* pHead;
	Node* pTail;
	int Count;
};


void Push_Back(List* _List, int _Data);
void Push_Front(List* _List, int _Data);
void Release(List* _List);

void disPlay(const List* _List);