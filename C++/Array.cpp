#include <stdlib.h>
#include "Array.h"
#include <assert.h>


void Release(Array* _Arr) {
	if (_Arr->pData != nullptr) {
		free(_Arr->pData);
	}

	_Arr->pData = nullptr;
	_Arr->Limit = 0;
	_Arr->Current = 0;
}

void Init(Array* _Arr) {
	_Arr->Limit = 2;
	_Arr->Current = 0;
	_Arr->pData = (int*)malloc(sizeof(int) * _Arr->Limit);
}

void push(Array* _Arr, int item) {
	if (_Arr->Current >= _Arr->Limit) {
		int newLimit = _Arr->Limit * 2;
		Reserve(_Arr, newLimit);
	}
	_Arr->pData[_Arr->Current++] = item;
}

int GetData(const Array* _Arr, int _Idx) {
	assert(_Idx < _Arr->Current);
	return _Arr->pData[_Idx];
}

void SetData(Array* _Arr, int _Idx, int _Data) {
	assert(_Idx < _Arr->Current);
	_Arr->pData[_Idx] = _Data;
}

void disPlay(const Array* _Arr) {
	printf("[");
	for (int i = 0; i < _Arr->Current; i++) {
		printf("%d, ", GetData(_Arr, i));
	}
	printf("]\n");
}

//공간을 미리 확보해둔다.
void Reserve(Array* _Arr, int _Size) {
	//기존 Limit 개수보다 같거나 적은 크기로 예약 불가능
	/*
	if (_Size <= _Arr->Limit) {
		assert(nullptr);		//중단
	}*/
	assert(_Size > _Arr->Limit);		//해당 조건 실패시 중단됨 (거짓조건 == 0 == nullptr)
	int* newpData = (int*)malloc(sizeof(int) * _Size);
	for (int i = 0; i < _Arr->Current; i++) {
		newpData[i] = _Arr->pData[i];
	}
	free(_Arr->pData);
	_Arr->Limit = _Size;
	_Arr->pData = newpData;
}

void Resize(Array* _Arr, int _Size) {
	assert(_Size > _Arr->Limit);		//해당 조건 실패시 중단됨 (거짓조건 == 0 == nullptr)
	int* newpData = (int*)malloc(sizeof(int) * _Size);
	for (int i = 0; i < _Arr->Current; i++) {
		newpData[i] = _Arr->pData[i];
	}
	for (int i = _Arr->Current; i < _Size; i++) {
		newpData[i] = 0;
	}
	free(_Arr->pData);
	_Arr->Limit = _Size;
	_Arr->Current = _Size;
	_Arr->pData = newpData;
}