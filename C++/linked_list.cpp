#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "linked_list.h"

void Push_Back(List* _List, int _Data) {
	//1. 입력된 데이터가 리스트의 첫번째인 경우
	//2. 1개이상 데이터를 가진 경우
	Node* pNewNode = (Node*)malloc(sizeof(Node));
	pNewNode->Data = _Data;
	pNewNode->pNext = nullptr;

	if (_List->pHead == nullptr) {
		_List->pHead = pNewNode;
		_List->pTail = pNewNode;
	}
	else {
		Node* tail = _List->pTail;
		tail->pNext = pNewNode;
		_List->pTail = pNewNode;
	}
	_List->Count++;
}

void Push_Front(List* _List, int _Data) {
	Node* pNewNode = (Node*)malloc(sizeof(Node));
	pNewNode->Data = _Data;
	pNewNode->pNext = nullptr;

	if (_List->pHead == nullptr) {
		_List->pHead = pNewNode;
		_List->pTail = pNewNode;
	}
	else {
		pNewNode->pNext = _List->pHead;
		_List->pHead = pNewNode;
	}
	_List->Count++;
}

void Release(List* _List) {
	Node* pNode = _List->pHead;
	while (pNode) {
		Node* pCurNode = pNode;
		pNode = pNode->pNext;
		free(pCurNode);
	}
	/*
	for (; _List->Count > 0; _List->Count--) {
		Node* pCurNode = pNode;
		pNode = pNode->pNext;
		free(pCurNode);
	}*/
	_List->Count = 0;
	_List->pHead = nullptr;
	_List->pTail = nullptr;
}

void disPlay(const List* _List) {
	Node* pNode = _List->pHead;
	printf("size :: %d {",_List->Count);
	while (pNode) {
		printf("%d -> ", pNode->Data);
		pNode = pNode->pNext;
	}
	printf("}\n");
}