//사용자 정의 리스트 클래스 만들기 및 메모리 누수 디버깅하기

#include <iostream>
using std::cout;
using std::cin;
using std::endl;

#include <vector>
using std::vector;

#include <list>
using std::list;

#include <stdio.h>
#include "CList.h"

int main() {
	//메모리 누수 체크, 중단점 + 디버깅 중지로 비정상종료햇을시 체크가 안 될 수 있으므로 반드시 끝까지 디버깅 하면서 체크
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	CList<int> mylist;
	list<int> listInt;
	for (int i = 0; i < 10; ++i) {
		mylist.push_back(i);
		listInt.push_back(i);
	}
	
	cout << "list :: {";
	for (list<int>::iterator iter = listInt.begin(); iter != listInt.end(); ++iter) {
		cout << *iter << " <-> ";
	}
	cout << "}" << endl;


	//mylist.reverse();
	for (CList<int>::iterator iter = mylist.begin(); iter != mylist.end(); ) {
		int Data = *iter;
		if (Data > 8) {
			iter = mylist.erase(iter);
		}
		else {
			++iter;
		}
	}
	
	for (CList<int>::iterator iter = mylist.begin(); iter != mylist.end(); ++iter) {
		int Data = *iter;
		if (Data == 7) {
			for (int i = 0; i < 2; ++i) {
				iter = mylist.insert(iter, 20);
				++iter;
			}
		}
	}
	cout << "CList :: {";
	for (CList<int>::iterator iter = mylist.begin(); iter != mylist.end(); ++iter) {
		cout << *iter << " <-> ";
	}
	cout << "}" << endl;
	return 0;
}