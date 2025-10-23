//템플릿을 이용한 동적배열과 동적배열의 iterator(반복자) 구현
#pragma once
#include <assert.h>
#include <stdio.h>
#include <iostream>

//클래스 템플릿
template<typename T>
class CArray {
private:
	T* m_Data;
	int m_Size;
	int m_Capacity;

public:
	void push_back(const T& _Data);
	void reserve(int _Count);
	
	void disPlay() const;
	T at(int _idx) const;
	int size() const;
	int capacity() const;

	T& operator [](int _idx);

	CArray();
	~CArray();

	class iterator;
	iterator begin();
	iterator end();		//컨테이너의 마지막 자료형 "다음"을 가르키는 데이터
	void clear();
	iterator erase(iterator& _Iter);
	iterator insert(const iterator& _Iter,const T& _Data);

	class iterator {
		friend class CArray<T>;		//private 멤버변수들을 CArray의 멤버함수에서도 참조할 수 있게 한다.
	private:
		CArray<T>* m_Owner;
		int m_Idx;					//-1인 경우, 해당 iterator는 end iterator이다.
	public:
		iterator& operator++() {		//전위 연산자
			//End iterator에 ++ 호출할 경우 중단
			assert(-1 != this->m_Idx);
			if (++this->m_Idx >= m_Owner->m_Size) {
				this->m_Idx = -1;
			}
			return *this;
		}
		iterator operator ++(int) {		//후위 연산자
			//End iterator에 ++ 호출할 경우 중단
			assert(-1 != this->m_Idx);

			//iterator temp(this->m_Owner, this->m_Idx);
			iterator temp(*this);			//디폴트 복사 생성자 사용(객체 레퍼런스를 인자로 받음)
			if (++this->m_Idx >= m_Owner->m_Size) {
				this->m_Idx = -1;
			}
			return temp;
		}
		iterator& operator --() {
			assert(0 != this->m_Idx);
			if (this->m_Idx == -1) {
				assert(this->m_Owner->m_Size > 0);
				this->m_Idx = this->m_Owner->m_Size - 1;
			}
			else {
				--this->m_Idx;
			}
			return *this;
		}
		iterator operator --(int) {
			iterator temp(*this);
			--(*this);
			return temp;
		}
		T operator *() const {
			assert(-1 != m_Idx);
			//이너 클래스는 자기가 포함된 클래스의 private 멤버변수에 접근 가능함(m_Owner->m_Data 접근)
			return this->m_Owner->m_Data[this->m_Idx];			
		}
		iterator& operator +(const int _Count) const {
			this->m_Idx += _Count;
			if (this->m_Idx >= m_Owner->m_Size) {
				this->m_Idx = -1;
			}
			return *this;
		}
		bool operator != (const iterator& _Other) const {
			return (this->m_Idx != _Other.m_Idx || this->m_Owner != _Other.m_Owner);
		}
		bool operator == (const iterator& _Other) const {
			return (this->m_Idx == _Other.m_Idx && this->m_Owner == _Other.m_Owner);
		}
		int getIdx() const {
			return this->m_Idx;
		}

		iterator() : m_Owner(nullptr), m_Idx(0) {

		}
		iterator(CArray<T>* _Owner, int _idx) : m_Owner(_Owner), m_Idx(_idx) {

		}
		~iterator() {
		}
	};
};

template<typename T>
typename CArray<T>::iterator CArray<T>::begin() {
	iterator iter(this, 0);
	return iter;
}

template<typename T>
typename CArray<T>::iterator CArray<T>::end() {
	iterator iter(this, -1);
	return iter;
}

template<typename T>
typename CArray<T>::iterator CArray<T>::erase(iterator& _Iter) {		//템플릿으로 구현한 객체 멤버함수의 이너클래스 앞에는 typename 붙여주기
	assert(this == _Iter.m_Owner	//다른 컨테이너 객체의 iterator 사용하는것 방지하기
	&& -1 != _Iter.m_Idx		//iterator 클래스 내부에 friend class CArray; 선언하여 CArray 멤버함수에서 iterator 멤버변수에 접근 가능해짐
	&& _Iter.m_Idx < this->m_Size);		//iterator가 컨테이너가 보유한 데이터를 초과한 곳을 가리켜선 안된다
	for (int i = _Iter.m_Idx; i < this->m_Size - 1; ++i) {
		this->m_Data[i] = this->m_Data[i + 1];
	}
	//컨테이너가 보유한 데이터 개수를 1개 줄인다
	if (--this->m_Size == _Iter.m_Idx) {
		_Iter.m_Idx = -1;
	}
	iterator NextIter(this, _Iter.m_Idx);
	_Iter.m_Idx = -1;			//받을 인자를 사용할 수 없게 만들어줌
	_Iter.~iterator();
	return NextIter;
}

template<typename T>
typename CArray<T>::iterator CArray<T>::insert(const iterator& _Iter,const T& _Data) {
	assert(this == _Iter.m_Owner && -1 != _Iter.m_Idx && _Iter.m_Idx < this->m_Size);
	//end iterator insert == push back
	if (-1 == _Iter.m_Idx) {
		this->push_back(_Data);
		return _Iter;
	}
	if (++this->m_Size >= this->m_Capacity) {
		int newCapacity = this->m_Capacity * 2;
		T* pNewData = new T[newCapacity];
		for (int i = 0; i < _Iter.m_Idx; ++i) {
			pNewData[i] = this->m_Data[i];
		}
		pNewData[_Iter.m_Idx] = _Data;
		for (int i = _Iter.m_Idx + 1; i < this->m_Size;++i) {
			pNewData[i] = this->m_Data[i - 1];
		}
		delete[] this->m_Data;
		this->m_Capacity = newCapacity;
		this->m_Data = pNewData;
	}
	else {
		for (int i = this->m_Size - 1; i >= _Iter.m_Idx + 1; --i) {
			this->m_Data[i] = this->m_Data[i - 1];
		}
		this->m_Data[_Iter.m_Idx] = _Data;
	}
	return _Iter;
}

template<typename T>
void CArray<T>::clear() {
	delete[] this->m_Data;
	this->m_Size = 0;
	this->m_Capacity = 2;
	this->m_Data = new T[this->m_Capacity];
}

//템플릿 클래스 생성시, 컴파일 시간에 클래스의 구현(멤버함수)가 작성되어야 함. 따라서 전방선언 후 linking이 불가능
//->헤더에다가 전방선언 및 구현이 모두 작성되어 있어야 한다.
template<typename T>
CArray<T>::CArray() : m_Data(nullptr), m_Size(0), m_Capacity(2) {
	m_Data = new T[m_Capacity];
}

template<typename T>
CArray<T>::~CArray() {
	delete[] this->m_Data;
}

template<typename T>
void CArray<T>::push_back(const T& _Data) {
	if (this->m_Size >= this->m_Capacity) {
		int newLimit = this->m_Capacity * 2;
		this->reserve(newLimit);
	}
	m_Data[m_Size++] = _Data;
}
template<typename T>
void CArray<T>::reserve(int _Count) {
	assert(this->m_Capacity < _Count);
	T* pNew = new T[_Count];
	for (int i = 0; i < this->m_Size; i++) {
		pNew[i] = this->m_Data[i];
	}
	delete[] this->m_Data;
	this->m_Capacity = _Count;
	this->m_Data = pNew;
}
template<typename T>
T CArray<T>::at(int _idx) const {
	assert(this->m_Size > _idx);
	return this->m_Data[_idx];
}
template<typename T>
int CArray<T>::size() const {
	return this->m_Size;
}
template<typename T>
int CArray<T>::capacity() const {
	return this->m_Capacity;
}
template<typename T>
T& CArray<T>::operator[] (int _idx) {
	assert(this->m_Size > _idx);
	return this->m_Data[_idx];
}
template<typename T>
void CArray<T>::disPlay() const {
	printf("[");
	for (int i = 0; i < this->m_Size; i++) {
		std::cout << this->at(i) << ", ";
	}
	printf("]\n");
}
