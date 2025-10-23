//템플릿을 이용해 다양한 자료형을 담는 동적배열을 반복구현 없이 선언하기

#include <iostream>
#include "CArray.h"
#include <vector>
using std::vector;

#include <list>
using std::list;

class My {
private:
	short m_s;
public:
	void disPlay() {
		std::cout << this->m_s << std::endl;
	}
	My& operator + (My _Other){
		My my;
		my.m_s = this->m_s + _Other.m_s;
		return my;
	}
	My() : m_s(0) {

	}
	My(short _s) : m_s(_s) {

	}
	~My() {

	}
};

//함수 템플릿 (틀)
template<typename T>
T Add(T _a, T _b) {
	return _a + _b;
}



/*
int Add(int _a, int _b) {
	return _a + _b;
}

My Add(My _1, My _2) {
	return _1 + _2;
}

float Add(float _f1, float _f2) {
	return _f1 + _f2;
}*/


int main() {
	int a = Add<int>(3, 5);
	std::cout << a << std::endl;
	My my = Add<My>(My(2), My(55));
	my.disPlay();
	std::cout << Add<float>(0.5, 0.25) << std::endl;

	//클래스 템플릿에 원하는 타입을 전달해서 사용할 클래스를 요청하기
	CArray<int> arr;
	CArray<float> farr;
	vector<int> vecInt;
	for (int i = 0; i < 10; i++) {
		arr.push_back(i);
		farr.push_back(i * 0.1);
		vecInt.push_back(i);
	}
	arr.disPlay();
	farr.disPlay();
	printf("%d\n", vecInt[5]);
	
	vector<int>::iterator iter = vecInt.begin();
	vecInt.insert(iter, 50);		//push_front 동적배열에서 사용하기

	return 0;
}