#pragma once

#include <stdio.h>
#include <iostream>
#include <stdlib.h>

//동적 배열(가변배열)
struct Array {
	int* pData;
	int Limit;
	int Current;
};

void Release(Array* _Arr);
void Init(Array* _Arr);
void push(Array* _Arr, int item);
void disPlay(const Array* _Arr);

void SetData(Array* _Arr, int _Idx, int _Data);

int GetData(const Array* _Arr, int _Idx);
void Resize(Array* _Arr, int _Size);
void Reserve(Array* _Arr, int _Size);