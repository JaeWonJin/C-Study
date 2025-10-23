//클래스 멤버함수를 연산자 오버로딩으로 기본 연산자를 사용해 호출하기
#include <stdio.h>
#include <stdlib.h>


//연산자 오버로딩
class CData {
private:
	int m_i;
	long long m_ll;

public:
	void SetInt(int _i) {
		this->m_i = _i;
	}
	void SetLongLong(int _ll) {
		this->m_ll = _ll;
	}
	int GetInt() const {				//내부 멤버변수 값을 변경할 것이 아니라면 멤버함수에 const를 붙여서 명시해주기
		return this->m_i;
	}
	long long GetLongLong() const {		//내부 멤버변수 값을 변경할 것이 아니라면 멤버함수에 const를 붙여서 명시해주기
		return this->m_ll;
	}
	void disPlay() {
		printf("%d\t%lld\n", this->m_i, this->m_ll);
	}
	CData() : m_i(0), m_ll(0){

	}
	~CData() {

	}

	//연산자 오버로딩
	CData* operator + (const CData* _Other) const{
		CData* pData = new CData;
		pData->m_i = this->m_i + _Other->m_i;
		pData->m_ll = this->m_ll + _Other->m_ll;
		return pData;
	}
	CData& operator + (const CData& _Other) const{		//const 레퍼런스, 맴버 함수의 상수화
		CData data;
		data.m_i = this->m_i + _Other.m_i;
		data.m_ll = this->m_ll + _Other.m_ll;

		//_Other.m_i = 10; //-> const 레퍼런스를 이용하여 외부 객체의 맴버를 수정 못하게 방지하기
		//this->m_i = 30; //-> 맴버 함수의 상수화를 이용하여 해당 맴버함수를 호출시킨 객체의 수정 방지하기
		return data;
	}
	bool operator == (int _Other) {
		return this->m_i == _Other;
	}
};

//	연산자 오버로딩 전역함수 버전

CData operator + (const CData& _Right, const CData& _Left) {
	CData data;
	data.SetInt(_Right.GetInt() + _Left.GetInt());
	data.SetLongLong(_Right.GetLongLong() + _Left.GetLongLong());
	return data;
}

//전역함수가 필요한 경우
bool operator == (int _Data, const CData& _Inst) {
	return _Data == _Inst.GetInt();		//_Inst 는 const 레퍼런스라서 const 멤버함수만 호출할 수 있다.(일반 멤버함수는 멤버변수를 수정할 수도 있음)
}

int main() {
	CData d1, d2;
	d1.SetInt(10);
	d1.SetLongLong(10);
	d2.SetInt(20);
	d2.SetLongLong(50);
	

	CData* pd3 = d1 + &d2;		// == d1.operator+(&d2);
	pd3->disPlay();

	CData d3 = d1 + d2;			//레퍼런스를 사용하여 불필요한 & 제거
	d3.disPlay();

	int value = 100;
	int& ref = value;
	printf("%d %d\n", value, ref);

	if (d1 == 10) {		//d1.operator==(10)
		printf("d1.m_i 이 10이다.\n");
	}
	if (10 == d1) {		//operator==(10, d1)
		printf("d1.m_i 이 10이다2.\n");
	}
	//연산자 오버로딩을 객체 호출 없이 사용하고 싶으면? -> 전역 operator 함수로 작성
	return 0;
}