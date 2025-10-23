#include <iostream>
using std::cout;
using std::cin;
using std::endl;

enum DIRECTION{
	LEFT,
	DOWN,
	RIGHT,
	UP,
};

int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0, -1 };

void addDir(int& _dir) {
	if (UP == _dir) {
		_dir = LEFT;
	}
	else {
		++_dir;
	}
}

bool IsOutside(int _x, int _y, int _n) {
	return !((_x >= 0) && (_x < _n) && (_y >= 0) && (_y < _n));
}

bool IsFilled(int _x, int _y, int** _Arr2D) {
	return _Arr2D[_y][_x];
}

void setSquare(int** _Arr2D, int _n) {
	for (int j = 0; j < _n; ++j) {
		for (int i = 0; i < _n; ++i) {
			_Arr2D[j][i] = 0;
		}
	}
	int val = 1;
	int cmp = _n * _n;
	int x = 0;
	int y = 0;
	int dir = LEFT;
	for (int i = 0; i < cmp; ++i) {
		_Arr2D[y][x] = val;
		int newX = x + dx[dir];
		int newY = y + dy[dir];
		if (IsOutside(newX, newY, _n) || IsFilled(newX, newY, _Arr2D)) {
			addDir(dir);
			x += dx[dir];
			y += dy[dir];
		}
		else {
			x = newX;
			y = newY;
		}
		++val;
	}
}

void printSquare(int** _Arr2D, int _n) {
	for (int j = 0; j < _n; ++j) {
		for (int i = 0; i < _n; ++i) {
			cout << _Arr2D[j][i] << " ";
		}
		cout << endl;
	}
}

int main() {
	int n = 0;
	int cnt = 0;
	cin >> n;
	int** Arr2D = new int* [n];
	for (int j = 0; j < n; ++j) {
		Arr2D[j] = new int[n];
	}
	setSquare(Arr2D, n);
	printSquare(Arr2D, n);
	return 0;
}