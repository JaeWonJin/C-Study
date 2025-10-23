//비슷한 기능을 하지만, 구현이 서로 다른 기능들을 이너 클래스로 이름을 통일시켜 구현하기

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


class Out {
private:
	int m_i;
public:
	Out() {
		this->m_i;
	}
public:		//이너 클래스도 접근 제한자의 영향을 받으므로, 외부에서 선언하기 위해서 public 안에 선언
	//이너 클래스(inner class) - 클래스 내부에 선언된 클래스
	class In {	
	private:
		int m_In;
	public:
		In() {
			this->m_In;

		}
	};
};

class Other {

public:
	class In {
	private:
		long long m_ll;
	};
};

int main() {
	// 이너 클래스 선언
	// 이너 클래스는 자신을 포함한 클래스의 private에 선언된 멤버변수에 접근 가능하다.
	Out::In in;
	//out과 in은 별개의 클래스이므로, out에 in의 공간이 따로 선언되지 않음. 
	//선언 위치가 내부일뿐, out, in은 별개의 자료형(클래스)이다.
	Out out;
	//이너 클래스의 장점 : 1. 비슷한 역할을 하는 클래스의 이름이 겹치는 것을 막아줌 
	// ex : -> 여러 자료구조들의 iterator : 하는 역할은 비슷하지만 순회 방식이 다르므로 기능이 다름. 따라서 이너 클래스로 구현
	//

	// 디자인 패턴 - 자주 설계하는 패턴들을 정리해 놓은 것


	// iterator (반복자)
	// iterator pattern (반복자 패턴)

	// 각 컨테이너(자료구조)별로, 자신이 관리하는 데이터에 접근할 수 있는 기능을 가진 iterator를 함께 제공하는 패턴
	// 동적 배열 - iterator가 연속된 메모리를 순회, 이진 트리 - 중위 순회, 연결 리스트 - head에서 tail까지 순회
	// iterator : 컨테이너의 특징에 상관없이 통일성 있는 구조를 제공함.

	//vector, list
	vector<int> vecInt;
	list<int> listInt;

	for (int i = 0; i < 10; i++) {
		vecInt.push_back(i + 1);
		listInt.push_back(i + 1);
	}

	cout << "vector :: [";
	for (vector<int>::iterator iter = vecInt.begin(); iter != vecInt.end(); iter++) {
		cout << *iter << ", ";
	}
	cout << "]" << endl;

	cout << "list :: {";
	for (list<int>::iterator iter = listInt.begin(); iter != listInt.end(); iter++) {
		cout << *iter << " -> ";
	}
	cout << "} " << endl;

	//사용자 지정 이너클래스(iterator)
	CArray<int> arrInt;
	for (int i = 0; i < 10; i++) {
		arrInt.push_back(i);
	}

	CArray<int>::iterator myiter;		//CArray의 이너 클래스 iterator 선언
	cout << "CArray :: [";
	for (myiter = arrInt.begin(); myiter != arrInt.end(); myiter++) {
		cout << *myiter << ", ";
	}
	cout << "]" << endl;

	return 0;
}