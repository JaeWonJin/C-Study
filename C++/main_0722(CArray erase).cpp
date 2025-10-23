//사용자 정의 동적 배열에서 .erase, --연산자 등 구현하기
#include <iostream>
using std::cout;
using std::cin;
using std::endl;

#include <vector>
using std::vector;

#include <list>
using std::list;

#include <stdio.h>
#include "CArray.h"

int main() {
	vector <int> vecInt;
	CArray <int> arrInt;
	for (int i = 0; i < 10; ++i) {
		vecInt.push_back(i);
		arrInt.push_back(i);
	}

	for (vector<int>::iterator iter = vecInt.begin(); iter != vecInt.end(); ) {
		int Data = *iter;
		if (Data >= 5 && Data <= 8) {
			iter = vecInt.erase(iter);
		}
		else {
			++iter;
		}
	}
	cout << "vector :: [";
	for (vector<int>::iterator iter = vecInt.begin(); iter != vecInt.end(); ++iter) {
		cout << *iter << ", ";
	}
	cout << "]" << endl;

	for (CArray<int>::iterator iter = arrInt.begin(); iter != arrInt.end(); ) {
		int Data = *iter;
		if (Data >= 5) {
			iter = arrInt.erase(iter);
		}
		else {
			++iter;
		}
	}
	cout << "CArray :: [";
	for (CArray<int>::iterator iter = arrInt.begin(); iter != arrInt.end(); ++iter) {
		cout << *iter << ", ";
	}
	cout << "]" << endl;
	CArray<int>::iterator myiter = arrInt.begin();
	++myiter;
	++myiter;
	arrInt.insert(myiter, 10);
	arrInt.insert(myiter, 10);
	cout << "CArray :: [";
	for (CArray<int>::iterator iter = arrInt.begin(); iter != arrInt.end(); ++iter) {
		cout << *iter << ", ";
	}
	cout << "]" << endl;

	cout << "CArray :: [";
	for (CArray<int>::iterator iter = --arrInt.end(); ; --iter) {
		cout << *iter << ", ";
		if (iter == arrInt.begin()) {
			break;
		}
	}
	cout << "]" << endl;
	return 0;
}