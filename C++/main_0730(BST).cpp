
#include <iostream>
using std::cout;
using std::cin;
using std::endl;
#include <set>

//template의 인자를 두개 이상 사용하기
template<typename T1, typename T2>
struct Test {
	T1 data;
	T2 data2;
};

//트리의 정의
// 시작점에서 출발시 자기 자신에게 돌아오는 순회가 불가능한 그래프

//이진 트리
// 1. 각 노드가 최대 두개의 자식 노드를 가지는 트리
// 2. 포화 상태 : 리프노드를 제외한 모든 노드가 자식 노드를 최대로 가지고 있는 상태

//완전 이진트리 -> 주로 배열로 구현한다
//				1
//			2		3
//		  4  5	   6   7
//       89 1011 1213 1415
//  - 인덱싱으로 접근가능
//  - 부모-> 자식노드로 갈때 : 인덱스*2, 인덱스*2 + 1
//  - 자식 -> 부모노드로 갈때 : (인덱스)/2
//			  
// 1. 자식을 채울 때 레벨의 왼쪽에서 오른쪽으로 끝까지 채우는 순서로 채워지는 이진트리(1, 2, 3, 4, 5 ... 순으로 채워짐)

//이진 탐색
// 1. 데이터가 정렬되어 있어야 한다.
// 2. O(logN)의 시간 복잡도

//이진탐색트리(BinarySearchTree) (이진탐색 + 이진트리)
// 1. 데이터를 루트부터 추가한다.
// 2. 입력하려는 데이터가 루트노드보다 작으면 왼쪽자식으로, 크면 올느쪽자식으로 연결
// 3. 해당 자리에 이미 노드가 있으면 위의 과정을 반복한다.
// 4. 자리가 비어있으면 그 위치에 추가한다.
//반복자 순회시 중위순회를 기준으로 순회한다(중위순회시 이진탐색트리의 데이터들을 오름차순으로 순회하게된다.)
// <cf> 
// - 전위순회(pre-order : parent - left - right), 
// - 중위순회(in-order : left - parent - right 순서로 순회), 
// - 후위순회(post-order : left - right - parent)

//이진탐색트리 + 자가균형(Self-Balance)기능 추가 필요함 
// ex : AVL tree, Red-Black tree


int main() {
	Test<int, float> t = {};

	//Set
	std::set<int> myset;
	myset.insert(500);
	myset.insert(1000);
	myset.insert(200);

	std::set<int>::iterator iter = myset.find(500);		//값이 없을시 end iterator 반환
	if (500 == *iter) {
		int a = 30;
	}
	for (std::set<int>::iterator iter = myset.begin(); iter != myset.end(); ++iter) {
		cout << *iter << endl;
	}
	return 0;
}