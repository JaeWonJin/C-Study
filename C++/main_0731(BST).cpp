#include <iostream>
using std::cout;
using std::cin;
using std::endl;

#include <set>
#include <map>
using std::set;
using std::map;				//중복된 key값 허용X
using std::multimap;		//중복된 key값 허용O, 연결리스트로 중복된 key값 연결시켜줌
using std::make_pair;

#include "BST.h"

int main() {
	//메모리 누수 체크, 중단점 + 디버깅 중지로 비정상종료햇을시 체크가 안 될 수 있으므로 반드시 끝까지 디버깅 하면서 체크
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	set<int> intset;
	map<int, float> testMap;
	testMap.insert(make_pair(500, 1.1f));
	testMap.insert(make_pair(1000, 2.4f));
	map<int, float>::iterator iter = testMap.begin();
	
	for (map<int, float>::iterator iter = testMap.begin(); iter != testMap.end(); ++iter) {
		int i = iter->first;
		float f = iter->second;
		cout << i << ", " << f << endl;
	}
	cout << endl;

	BST<int, float> myMap;
	myMap.insert(Make_Pair(500, 1.1f));
	myMap.insert(Make_Pair(200, 1.1f));
	myMap.insert(Make_Pair(400, 1.1f));
	myMap.insert(Make_Pair(800, 1.1f));
	myMap.insert(Make_Pair(600, 1.1f));
	myMap.insert(Make_Pair(700, 1.1f));

	BST<int, float>::iterator bstiter1 = myMap.find(500);
	BST<int, float>::iterator bstiter2 = myMap.begin();

	for (BST<int, float>::iterator iter = myMap.begin(); iter != myMap.end(); ++iter) {
		int i = (*iter).first;
		int f = (*iter).second;
		cout << iter->first << ", " << iter->second << endl;
	}
	cout << endl;
	//myMap.disPlay();
	return 0;
}