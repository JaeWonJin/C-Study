#include "CArray.h"
#include <assert.h>
#include <stdio.h>
#include <iostream>
/*
CArray::CArray() : m_Data(nullptr), m_Size(0), m_Capacity(2) {
	m_Data = new T[m_Capacity];
}

CArray::~CArray() {
	delete[] m_Data;
}

void CArray::push_back(T _Data) {
	if (this->m_Size >= this->m_Capacity) {
		int newLimit = this->m_Capacity * 2;
		this->reserve(newLimit);
	}
	m_Data[m_Size++] = _Data;
}

void CArray::reserve(int _Count) {
	assert(this->m_Capacity < _Count);		
	int* pNew = new int[_Count];
	for (int i = 0; i < this->m_Size; i++) {
		pNew[i] = this->m_Data[i];
	}
	delete[] this->m_Data;
	this->m_Capacity = _Count;
	this->m_Data = pNew;
}

int CArray::at(int _idx) const{
	assert(this->m_Size > _idx);
	return this->m_Data[_idx];
}

int CArray::size() const {
	return this->m_Size;
}

int CArray::capacity() const {
	return this->m_Capacity;
}

int CArray::operator[] (int _idx)const{
	assert(this->m_Size > _idx);
	return this->m_Data[_idx];
}

int& CArray::operator[] (int _idx) {
	assert(this->m_Size > _idx);
	return this->m_Data[_idx];
}

void CArray::disPlay() const{
	printf("[");
	for (int i = 0; i < this->m_Size; i++) {
		std::cout << this->at(i) << std::endl;
		//printf("%d, ", this->at(i));
	}
	printf("]\n");
}*/
