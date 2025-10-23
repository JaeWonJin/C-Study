#include <stdio.h>

#define LENG 65535

//스택 오버플로우 : 무한 재귀호출로 인해 스택 메모리 한계치를 넘었을 때 데이터 유실 등 에러가 발생함

int Factorial(int _input) {
	static int dp[LENG];
	if (dp[_input]) {
		return dp[_input];
	}
	else if (_input <= 1) {
		dp[_input] = 1;
		return 1;
	}
	return Factorial(_input - 1) * _input;
}

int Fibonacci_forloop(int _input) {
	if (_input == 1 || _input == 2) {
		return 1;
	}

	int Prev1 = 1;
	int Prev2 = 1;
	int Value = 0;

	for (int i = 0; i < _input - 2; i++) {
		Value = Prev1 + Prev2;
		Prev1 = Prev2;
		Prev2 = Value;
	}
	return Value;
}

int Fibonacci_recursion(int _input) {
	if (_input <= 2) {
		return 1;
	}
	return Fibonacci_recursion(_input - 1) + Fibonacci_recursion(_input - 2);
}

int Fibonacci(int _input) {
	static int dp[LENG];
	if (dp[_input]) {
		return dp[_input];
	}
	else if (_input <= 2) {
		dp[_input] = 1;
		return 1;
	}
	return Fibonacci(_input - 1) + Fibonacci(_input - 2);
}

int main() {
	int n = 35;
	//printf("%d\n", Factorial(6));
	printf("%d\n", Fibonacci(n));
	printf("%d\n", Fibonacci_forloop(n));
	printf("%d\n", Fibonacci_recursion(n));
	return 0;
}