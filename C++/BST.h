#pragma once
#include <assert.h>
#include <stdio.h>
#include <iostream>

#include <iostream>
using std::cout;
using std::cin;
using std::endl;

#include "CList.h"

enum NODE_TYPE {
	PARENT,
	LCHILD,
	RCHILD,
	END,
};

template<typename T1, typename T2>
struct Pair {
	T1 first;
	T2 second;
	Pair(): first(), second(){

	}
	Pair(const T1& _first, const T2& _second) : first(_first), second(_second) {

	}
};

template<typename T1, typename T2>
class BSTNode {
private:
	Pair<T1, T2> pair;
	BSTNode<T1, T2>* arrNode[3];		//자료형의 열거형으로 코드 간소화 arrNode[PARENT] -> parent 포인터
	/*
	BSTNode<T1, T2>* Parent;
	BSTNode<T1, T2>* LeftChild;
	BSTNode<T1, T2>* RightChild;*/

public:
	template <typename T1, typename T2> friend class BST;
	BSTNode() : pair(Pair())
		, arrNode{} {
	}
	BSTNode(Pair<T1, T2> _Pair, BSTNode* _Parent = nullptr, BSTNode* _LChild = nullptr, BSTNode* _RChild = nullptr) : pair(_Pair)
		, arrNode{_Parent, _LChild, _RChild} {
	}
	~BSTNode() {

	}

	bool linkCheck(NODE_TYPE type) {
		return nullptr != this->arrNode[type];
	}
	bool HasRChild() const { return nullptr != arrNode[RCHILD]; }
	bool HasLChild() const { return nullptr != arrNode[LCHILD]; }
	bool IsRoot() const { return nullptr == arrNode[PARENT]; }
	bool IsLeaf() const { return (nullptr == arrNode[LCHILD]) && (nullptr == arrNode[RCHILD]); }
	bool IsLChild() const { return (this == arrNode[PARENT]->arrNode[LCHILD]); }
	bool IsRChild() const { return (this == arrNode[PARENT]->arrNode[RCHILD]); }
	bool IsFull() const { return this->HasLChild() && this->HasRChild(); }
};

template<typename T1, typename T2>
class BST {
private:
	BSTNode<T1, T2>* m_Root;
	unsigned int m_Size;
	void DeleteNode(BSTNode<T1, T2>* _Node);

public:
	BST(): m_Root(nullptr), m_Size(0) {

	}
	~BST() {
		clear();
	}

	void insert(const Pair<T1, T2>& _Pair);
	void disPlay();
	void in_order(BSTNode<T1, T2>* _pNode);
	void clear();

	BSTNode<T1, T2>* FindInorderSuccessor(BSTNode<T1, T2>* _Node);
	BSTNode<T1, T2>* FindInorderPredecessor(BSTNode<T1, T2>* _Node);
public:
	class iterator {
	private:
		BST<T1, T2>* m_Owner;
		BSTNode<T1, T2>* m_TargetNode;

	public:
		friend class BST<T1, T2>;
		iterator() : m_Owner(nullptr), m_TargetNode(nullptr) {

		}
		iterator(BST<T1, T2>* _Owner, BSTNode<T1, T2>* _Node) :m_Owner(_Owner), m_TargetNode(_Node) {

		}

		bool operator == (const iterator& _Other) {
			return (this->m_Owner == _Other.m_Owner) && (this->m_TargetNode == _Other.m_TargetNode);
		}
		bool operator != (const iterator& _Other) {
			return !(*this == _Other);
		}
		iterator& operator ++() {
			this->m_TargetNode = this->m_Owner->FindInorderSuccessor(this->m_TargetNode);
			return *this;
		}
		iterator operator ++(int) {
			iterator Copy(*this);
			++(*this);
			return Copy;
		}
		iterator& operator --() {
			this->m_TargetNode = this->m_Owner->FindInorderPredecessor(this->m_TargetNode);
			return *this;
		}
		iterator operator --(int) {
			iterator Copy(*this);
			--(*this);
			return Copy;
		}
		Pair<T1, T2>& operator*() {
			return this->m_TargetNode->pair;
		}
		Pair<T1, T2>* operator->() {
			return &(this->m_TargetNode->pair);
		}
	};

	iterator begin();
	iterator end();
	iterator find(const T1& _Key);
	iterator erase(iterator& _Iter);
};

template<typename T1, typename T2>
void BST<T1, T2>::clear() {
	if (nullptr == this->m_Root) {
		return;
	}
	//재귀함수 버전
	// DeleteNode(this->m_Root);

	//반복문 (레벨 순회)
	CList<BSTNode<T1, T2>*> queue;
	if (nullptr != this->m_Root) {
		queue.push_back(this->m_Root);
	}
	while (!queue.empty()) {
		BSTNode<T1, T2>* pNode = queue.front();
		queue.pop_front();
		if (pNode->HasLChild()) {
			queue.push_back(pNode->arrNode[LCHILD]);
		}
		if (pNode->HasRChild()) {
			queue.push_back(pNode->arrNode[RCHILD]);
		}
		cout << pNode->pair.first << endl;
		delete pNode;
	}
	this->m_Root = nullptr;
	this->m_Size = 0;
}

template<typename T1, typename T2>
void BST<T1, T2>::DeleteNode(BSTNode<T1, T2>* _Node) {
	if (_Node == this->m_Root) {
		this->m_Root = nullptr;
		this->m_Size = 0;
	}
	if (nullptr != _Node) {
		DeleteNode(_Node->arrNode[LCHILD]);
		DeleteNode(_Node->arrNode[RCHILD]);
		delete _Node;
	}
}

template <typename T1, typename T2>
typename BST<T1, T2>::iterator BST<T1, T2>::begin() {
	assert(this->m_Root);
	BSTNode<T1, T2>* pNode = this->m_Root;
	while (true) {
		if (nullptr == pNode->arrNode[LCHILD]) {
			break;
		}
		pNode = pNode->arrNode[LCHILD];
	}
	return iterator(this, pNode);
}

template <typename T1, typename T2>
typename BST<T1, T2>::iterator BST<T1, T2>::end() {
	return iterator(this, nullptr);
}

template <typename T1, typename T2>
typename BST<T1, T2>::iterator BST<T1, T2>::find(const T1& _Key) {
	BSTNode<T1, T2>* pNode = this->m_Root;
	NODE_TYPE DirType = NODE_TYPE::END;
	while (pNode) {
		T1 curKey = pNode->pair.first;
		if (_Key < curKey) {
			DirType = LCHILD;
		}
		else if(_Key > curKey) {
			DirType = RCHILD;
		}
		else {
			return iterator(this, pNode);
		}
		pNode = pNode->arrNode[DirType];
	}
	return this->end();
}

template <typename T1, typename T2>
typename BST<T1, T2>::iterator BST<T1, T2>::erase(iterator& _Iter) {
	assert(_Iter.m_Owner == this && nullptr != _Iter.m_TargetNode);
	BSTNode<T1, T2>* pLNode = _Iter.m_TargetNode;
}

template <typename T1, typename T2>
BSTNode<T1, T2>* BST<T1, T2>::FindInorderPredecessor(BSTNode<T1, T2>* _Node) {
	if (nullptr == _Node || _Node->HasLChild()) {
		_Node = (nullptr == _Node) ? (this->m_Root) : (_Node->arrNode[LCHILD]);
		while (true) {
			if (nullptr == _Node || !_Node->HasRChild()) {
				return _Node;
			}
			_Node = _Node->arrNode[RCHILD];
		}
	}
	else {
		while (true) {
			if (_Node->IsRoot() || _Node->IsRChild()) {
				return _Node->arrNode[PARENT];
			}
			_Node = _Node->arrNode[PARENT];
		}
	}
}

template <typename T1, typename T2>
BSTNode<T1, T2>* BST<T1, T2>::FindInorderSuccessor(BSTNode<T1, T2>* _Node) {
	assert(nullptr != _Node);
	//1. 오른쪽 자식이 있으면, 오른쪽 자식으로 간다.
	// 1-1. 왼쪽 자식이 없을 때까지 왼쪽으로 간다.
	//2. 오른쪽 자식이 없으면, 부모로 간다.
	// 2-1. 부모노드가 Null이면 null을 반환한다.
	// 2-2. 현재노드와 부모의 왼쪽자식과 일치할 때까지 올라간다.
	if (_Node->HasRChild()) {
		_Node = _Node->arrNode[RCHILD];
		while (true) {
			if (!_Node->HasLChild()) {
				return _Node;
			}
			_Node = _Node->arrNode[LCHILD];
		}
	}
	else {
		while (true) {
			if (_Node->IsRoot() || _Node->IsLChild()) {
				return _Node->arrNode[PARENT];
			}
			_Node = _Node->arrNode[PARENT];
		}
	}
}

template <typename T1, typename T2>
Pair<T1, T2> Make_Pair(const T1& _first, const T2& _second) {
	return Pair<T1, T2>(_first, _second);
}

template <typename T1, typename T2>
void BST<T1, T2>::insert(const Pair<T1, T2>& _Pair) {
	BSTNode<T1, T2>* pNewNode = new BSTNode<T1, T2>(Pair<T1, T2>(_Pair.first, _Pair.second));
	if (nullptr == this->m_Root) {
		this->m_Root = pNewNode;
	}
	else {
		BSTNode<T1, T2>* pNode = this->m_Root;
		T1 key = _Pair.first;
		NODE_TYPE DirType = NODE_TYPE::END;

		while (true) {
			T1 curKey = pNode->pair.first;
			/*
			if (curKey > key) {		//왼쪽 이동
				DirType = LCHILD;
				if (nullptr == pNode->arrNode[LCHILD]) {
					pNode->arrNode[LCHILD] = pNewNode;
					pNewNode->arrNode[PARENT] = pNode;
					break;
				}
				pNode = pNode->arrNode[LCHILD];
			}
			else if (curKey < key) {					//오른쪽 이동
				DirType = RCHILD;
				if (nullptr == pNode->arrNode[RCHILD]) {
					pNode->arrNode[RCHILD] = pNewNode;
					pNewNode->arrNode[PARENT] = pNode;
					break;
				}
				pNode = pNode->arrNode[RCHILD];
			}*/
			if (curKey > key) {		//왼쪽 이동
				DirType = LCHILD;
			}
			else if (curKey < key) {					//오른쪽 이동
				DirType = RCHILD;
			}
			else {
				delete pNewNode;
				return;
			}

			if (nullptr == pNode->arrNode[DirType]) {
				pNode->arrNode[DirType] = pNewNode;
				pNewNode->arrNode[PARENT] = pNode;
				break;
			}
			pNode = pNode->arrNode[DirType];
		}
	}
	++this->m_Size;
}

template <typename T1, typename T2>
void BST<T1, T2>::in_order(BSTNode<T1, T2>* _pNode) {
	if (nullptr != _pNode) {
		this->in_order(_pNode->arrNode[LCHILD]);
		cout << _pNode->pair.first << ", " << _pNode->pair.second << endl;
		this->in_order(_pNode->arrNode[RCHILD]);
	}
}

template <typename T1, typename T2>
void BST<T1, T2>::disPlay() {
	this->in_order(this->m_Root);
}