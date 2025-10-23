#pragma once
#include <assert.h>
#include <stdio.h>
#include <iostream>

template <typename T>
struct Node {
private:
	T Data;
	Node<T>* pNext;
	Node<T>* pPrev;

public:
	template <typename T> friend class CList;
	template <typename T> friend class iterator;
	Node() :Data(), pNext(nullptr), pPrev(nullptr) {			//Data() <- 안에 아무것도 안 넣으면 0이 된다.
	}
	Node(const T& _Data, Node<T>* _Next = nullptr, Node<T>* _Prev = nullptr) : Data(_Data), pNext(_Next), pPrev(_Prev) {
	}
};

template <typename T>
class CList {
private:
	Node<T>* m_Head;
	Node<T>* m_Tail;
	int m_Size;

public:
	void push_back(const T& _Data);
	void push_front(const T& _Data);
	void pop_front();
	T& front() {
		assert(nullptr != this->m_Head);
		return this->m_Head->Data;
	}
	bool empty() const { return !this->m_Head; }

	//리스트 안에 있는 데이터를 역순으로 뒤집기(과제)
	void reverse();

	void disPlay();

private:
	void reverse_loop();
	void reverse_recursion(Node<T>* _Node);

public:
	CList() : m_Head(nullptr), m_Tail(nullptr), m_Size(0) {
	}
	~CList() {
		Node<T>* pNode = this->m_Head;
		while (pNode) {
			Node<T>* pNext = pNode->pNext;
			delete pNode;
			pNode = pNext;
			/*
			Node<T>* pCurNode = pNode;
			pNode = pNode->pNext;
			delete pCurNode;*/
		}
		this->m_Head = nullptr;
		this->m_Tail = nullptr;
		this->m_Size = 0;
	}

	class iterator {
	private:
		CList<T>* m_Owner;
		Node<T>* m_Target;

	public:
		friend class CList<T>;
		iterator& operator ++() {
			assert(this->m_Target != nullptr);
			this->m_Target = this->m_Target->pNext;
			return *this;
		}
		iterator operator ++(int) {
			iterator temp(*this);
			++(*this);
			return temp;
		}
		iterator& operator--() {
			assert(nullptr != this->m_Target);
			this->m_Target = this->m_Target->pPrev;
			return *this;
		}
		iterator operator --(int) {
			iterator temp(*this);
			--(*this);
			return temp;
		}
		bool operator ==(const iterator& _Other) const {
			return (this->m_Target == _Other.m_Target) && (this->m_Owner == _Other.m_Owner);
		}
		bool operator !=(const iterator& _Other) const {
			return !((*this) == _Other);
			//return (this->m_Target != _Other.m_Target) || (this->m_Owner != _Other.m_Owner);
		}
		T& operator *() {
			assert(nullptr != this->m_Target);
			return this->m_Target->Data;
		}

		
		iterator() : m_Owner(nullptr), m_Target(nullptr) {

		}
		iterator(CList<T>* _Owner, Node<T>* _Node) : m_Owner(_Owner), m_Target(_Node) {

		}

	};

	iterator begin();
	iterator end();
	iterator erase(iterator& _Iter);
	iterator insert(iterator& _Iter, const T& _Data);
};

template <typename T>
void CList<T>::pop_front() {
	assert(nullptr != this->m_Head);
	Node<T>* pNext = this->m_Head->pNext;
	if (nullptr != pNext) {
		pNext->pPrev = nullptr;
	}
	else {
		this->m_Tail = nullptr;
	}
	delete this->m_Head;
	this->m_Head = pNext;
	--this->m_Size;
}

template <typename T>
typename CList<T>::iterator CList<T>::insert(CList<T>::iterator& _Iter, const T& _Data) {
	assert(this == _Iter.m_Owner);
	if (nullptr == _Iter.m_Target) {
		push_back(_Data);
		_Iter.m_Target = this->m_Tail;
	}
	else {
		Node<T>* pNewNode = new Node<T>(_Data, _Iter.m_Target, _Iter.m_Target->pPrev);
		if (_Iter.m_Target->pPrev) {
			_Iter.m_Target->pPrev->pNext = pNewNode;
		}
		else {
			this->m_Head = _Iter.m_Target;
		}
		_Iter.m_Target->pPrev = pNewNode;
		_Iter.m_Target = pNewNode;
		++this->m_Size;
	}
	return _Iter;
}

template<typename T>
typename CList<T>::iterator CList<T>::erase(CList<T>::iterator& _Iter) {
	assert(this == _Iter.m_Owner && nullptr != _Iter.m_Target);
	Node<T>* pNode = _Iter.m_Target;
	if (pNode->pPrev) {
		pNode->pPrev->pNext = pNode->pNext;
	}
	else {
		this->m_Head = pNode->pNext;
	}
	if (pNode->pNext) {
		pNode->pNext->pPrev = pNode->pPrev;
	}
	else {
		this->m_Tail = pNode->pPrev;
	}
	--this->m_Size;
	iterator NextIter(this, _Iter.m_Target->pNext);
	delete _Iter.m_Target;
	_Iter.~iterator();
	return NextIter;
}

template<typename T>
typename CList<T>::iterator CList<T>::begin() {
	return CList<T>::iterator(this, this->m_Head);
}

template<typename T>
typename CList<T>::iterator CList<T>::end() {
	return CList<T>::iterator(this, nullptr);
}

template<typename T>
void CList<T>::reverse() {
	//구현1 :: 반복문 루프로 구현
	//reverse_loop();

	//구현2 :: 재귀 호출로 구현
	reverse_recursion(this->m_Head);
}

template<typename T>
void CList<T>::reverse_loop(){
	Node<T>* pNode = this->m_Head;
	this->m_Head = this->m_Tail;
	this->m_Tail = pNode;
	while (pNode) {
		Node<T>* pNextNode = pNode->pNext;
		pNode->pNext = pNode->pPrev;
		pNode->pPrev = pNextNode;
		pNode = pNextNode;
	}
}

template<typename T>
void CList<T>::reverse_recursion(Node<T>* _Node){
	Node<T>* pTemp;
	if (_Node == nullptr) {
		pTemp = this->m_Head;
		this->m_Head = this->m_Tail;
		this->m_Tail = pTemp;
	}
	else {
		pTemp = _Node->pNext;
		_Node->pNext = _Node->pPrev;
		_Node->pPrev = pTemp;
		reverse_recursion(pTemp);
	}
}

template<typename T>
inline void CList<T>::push_back(const T& _Data) {
	Node<T>* pnewNode = new Node<T>(_Data, nullptr, this->m_Tail);
	if (nullptr == this->m_Head) {
		this->m_Head = pnewNode;
	}
	else {
		this->m_Tail->pNext = pnewNode;
	}
	this->m_Tail = pnewNode;
	++this->m_Size;
}

template<typename T>
inline void CList<T>::push_front(const T& _Data) {
	Node<T>* pnewNode = new Node<T>(_Data, this->m_Head, nullptr);
	if (nullptr == this->m_Head) {
		this->m_Tail = pnewNode;
	}
	else {
		this->m_Head->pPrev = pnewNode;
	}
	this->m_Head = pnewNode;
	++this->m_Size;
}

template<typename T>
inline void CList<T>::disPlay() {
	Node<T>* pNode = this->m_Head;
	cout << "{";
	while (pNode) {
		cout << pNode->Data << " <-> ";
		pNode = pNode->pNext;
	}
	cout << "}" << endl;
}