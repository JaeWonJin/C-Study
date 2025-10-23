//사용자 정의 클래스에서 이너 클래스로 iterator 구현하기
//복사 생성자 구현과 사용시 주의점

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

template <typename T>
void VectorClear(vector<T>& _vec) {
	_vec.clear();
	vector<T> temp;
	_vec.swap(temp);		//서로 관리하는 공간의 주소를 교체함
}

//복사 생성자
class CTestClass {
private:
	int m_i;
public:
	//기본 대입 연산자(디폴트로 구현됨)
	void operator = (const CTestClass& _Other) {
		this->m_i = _Other.m_i;
	}

public:
	//기본 생성자
	CTestClass() :m_i(0) {

	}
	//생성자 오버로딩
	CTestClass(int _i) : m_i(_i) {

	}

	//복사 생성자(디폴트로 구현됨)
	CTestClass(const CTestClass& _Origin) : m_i(_Origin.m_i){
		printf("기본 복사 생성자 호출\n");
	}


	//기본 소멸자
	~CTestClass() {

	}
};

void testFunc(CTestClass t) {		// 클래스 그 자체를 인자로 받을시, 복사 생성자 호출

}

int main() {
	vector<int> vecInt;
	list<int> listInt;
	for (int i = 0; i < 10; i++) {
		vecInt.push_back(i + 1);
		listInt.push_back(i + 1);
	}
	//vector clear
	//VectorClear<int>(vecInt);

	//vector, list erase
	//2~6 사이 값을 삭제하기
	for (vector<int>::iterator iter = vecInt.begin(); iter != vecInt.end(); ) {
		int Data = *iter;
		if (Data >= 2 && Data <= 6) {
			iter = vecInt.erase(iter);				//현재 인자로 받은 iterator를 삭제시켜주고, 그 다음 순서의 iterator를 반환시켜줌
		}
		else {
			++iter;									//중복해서 다음 데이터로 넘어가는것을 방지하기 위해, erase 할때는 다음 데이터로 이동하지 않는다.
		}
	}

	list<int>::iterator listIter = listInt.begin();
	listInt.erase(listIter);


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

	CArray<int> arrInt;
	for (int i = 0; i < 20; i++) {
		arrInt.push_back(i);
	}
	for (CArray<int>::iterator iter = arrInt.begin(); iter != arrInt.end(); ) {
		int Data = *iter;
		if (Data >= 5 && Data <= 15) {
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
	int value = *(myiter++);
	int value2 = *(++myiter);
	//CArray<int>::iterator* iterAddr1 = &(myiter++);		//후위 연산자 -> 복사된 값만 전달함, 후위연산자가 반환한 값의 주소를 참조할 수 없다.
	// 후위연산자는 원본을 반환하지 않음.
	//최적화 측면에서도 복사비용이 발생하기 때문에 전위 연산자를 사용하는것이 최적화 측면에서 더 좋다.
	CArray<int>::iterator* iterAddr2 = &(++myiter);


	//복사 생성자?
	CTestClass t0(100);
	CTestClass t1;
	testFunc(t0);
	
	//복사 생성자 주의점
	//1. 상속 과정에서 복사생성자를 직접 구현할 때(나중에 설명)
	//2. 대입 연산자와 구분
	// - 객체 생성과 동시에 대입연산자를 호출할 시, 복사생성자가 대신 호출된다.( 생성자 호출 + 대입연산자 호출의 두번 호출하는 비효율을 막기 위함)
	//
	//대입 연산자는 생성 이후에도 사용가능
	t1 = t0;		// t0.operator(t1); 대입 연산자는 연산자 오버로딩이 필요없다. -> 컴파일러가 자동으로 구현해 준다.

	//생성 직후에 호출(기본생성자 , 대입연산자 두번의 함수 호출 필요없이 한번에 해결)
	CTestClass t2(t0);
	CTestClass t3 = t0;		// 실제 작동은 복사 생성자가 호출된다.(대입연산자 실행 X)
	
	//3. 복사 생성자 구현시 기본 생성자와의 관계
	// - 복사 생성자도 생성자이므로 복사 생성자만 구현되어 있다면 기본 생성자가 자동으로 구현되지 않는다.
	// - 둘다 구현해놓지 않을 경우 컴파일러가 둘 모두 자동으로 구현해준다.

	return 0;
}