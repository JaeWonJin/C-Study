//문자 관련 자료형들의 초기화 및 사용방법
#include <iostream>
#include <assert.h>

int GetLength(const char* _String) {
	int i = 0;
	while (_String[i]) {
		++i;
	}
	return i;
}

char* StrCat(char* _Dest, int _BufferSize, const char* _Src) {
	assert(_BufferSize > GetLength(_Dest) + GetLength(_Src));
	char* cptr = _Dest + GetLength(_Dest);
	int i = 0;
	while (true) {
		*cptr = _Src[i];
		if (_Src[i] == 0) { break; }
		++cptr;
		++i;
	}
	return _Dest;
}

int StrCmp(const char* _cptr1, const char* _cptr2) {
	int len1 = strlen(_cptr1);
	int len2 = strlen(_cptr2);
	//삼항 연산자
	int loop = (len1 < len2) ? (len1) : (len2);
	len1 < len2 ? loop = len1 : loop = len2;

	int i = 0;
	while (true) {
		if (_cptr1[i] == _cptr2[i]) {
			if (_cptr1[i] == 0) {
				return 0;
			}
			++i;
		}
		else if(_cptr1[i] < _cptr2[i]){
			return -1;
		}
		else {
			return 1;
		}
	}
}

int main() {
	//문자열
	//문자 - 데이터 숫자를 아스키코드표에 대응해서 문자로 표현
	char c = '\n';
	short s = 98;
	
	char szArr[10] = {};
	szArr[0] = 97;
	szArr[1] = 98;
	szArr[2] = 99;
	szArr[3] = '\0';		//중간에 null문자 넣으면 해당 위치까지만 읽음
	szArr[4] = '2';
	szArr[5] = '5';
	szArr[6] = '6';

	char szArr2[10] = "kabye";		//문자열로 초기화도 가능함

	wchar_t sc = 89;		//2바이트짜리 문자 표현용 자료형
	wchar_t szwchar[10] = L"abc";	//데이터 최소단위가 2바이트 짜리 문자열을 초기화할 때는 옆에 L을 붙여준다.
	wchar_t wc = L'a';				//1개의 문자도 옆에 L을 붙여서 초기화

	//문자열 :: 연속된 메모리 공간에 문자가 나열됨, 문자열의 끝에는 반드시 null문자 \0가 온다.
	//null문자는 문자열의 끝을 알리는 용도

	char szName[20] = "abcdef";			//szName 주소에 문자열을 넣어줌 (지역 내부), 변경 가능
	const char* pString = "abcdef";		//Rom(read only memory)메모리에 있는 abcdef 문자열의 주소를 pString에 받아옴, 변경 불가능
	//컴파일 불가능 char* pString2 = "abcdef";
	//강제 캐스팅 시 컴파일은 가능, 그러나 const char 포인터와 같이 rom에 있는 문자열의 주소를 받아온 것이므로 읽기만 가능하고 변경불가능
	char* pString2 = (char*) "abcdef";	
	//동일한 문자열은 딱 1개씩만 ROM에 저장되어있음
	//pStr1, pStr2는 같은 주소에 저장, 문자열의 끝에는 null문자가 오므로 앞의 패턴이 같아도 뒤에 추가 데이터가 있을시 다른 주소에 저장
	//따라서 pStr1,pStr2와 pStr3는 다른 주소를 가르킴
	const char* pStr1 = "aabbccdd";	
	const char* pStr2 = "aabbccdd";
	const char* pStr3 = "aabbccddeeff";

	//ROM의 데이터를 수정하려는 경우 일반적인 경우 수정 불가능하며, 프로그램 중단등의 문제 발생
	
	// '\0' == 0
	int leng = GetLength(pStr3);
	leng = strlen(pStr3);

	//문자열 이어붙여주기
	char Dest[10] = "abc";
	const char* Src = "abcd";
	//strcat_s(Dest, 10, Src);			//Dest의 공간보다 더 큰 문자열을 넣지않도록 주의
	StrCat(Dest, 10, Src);

	//문자열 우열 비교		좌항의 우선순위가 높을 경우 -1, 우항의 우선순위가 높을 경우 1, 둘다 완전히 일치할 시 0 반환
	int value = StrCmp(Dest, Src);
	int value2 = StrCmp(Src, Dest);
	int value3 = StrCmp(Src, Src);

	return 0;
}