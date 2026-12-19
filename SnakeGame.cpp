#include <iostream>
#include <windows.h>
#include <conio.h>
#include <cmath> 
#include <ctime> 

using namespace std;

void gotoRowCol(int row, int col) {
	COORD scrn;
	HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	scrn.X = col;
	scrn.Y = row;
	SetConsoleCursorPosition(hOutput, scrn);
}

void color(int k)
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(hConsole, k);
}

void hideConsoleCursor()
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(hConsole, &cursorInfo);
	cursorInfo.bVisible = false;
	SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void getRowColbyLeftClick(int& rpos, int& cpos)
{
	HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
	DWORD Events;
	INPUT_RECORD InputRecord;
	SetConsoleMode(hInput, ENABLE_PROCESSED_INPUT | ENABLE_MOUSE_INPUT |
		ENABLE_EXTENDED_FLAGS);
	do
	{
		ReadConsoleInput(hInput, &InputRecord, 1, &Events);
		if (InputRecord.Event.MouseEvent.dwButtonState == FROM_LEFT_1ST_BUTTON_PRESSED)
		{
			cpos = InputRecord.Event.MouseEvent.dwMousePosition.X;
			rpos = InputRecord.Event.MouseEvent.dwMousePosition.Y;
			break;
		}
	} while (true);
}


#define up 1
#define down 2
#define left 3
#define right 4


struct position {
	int ri;
	int ci;
};

struct Snake {
	position* ps;
	int size;
	char sym;
	int score;
	int direc;
	char L, U, R, D;
};


void displaysnake(const Snake& s) {
	color(12);
	for (int i = 0; i < s.size; i++) {
		gotoRowCol(s.ps[i].ri, s.ps[i].ci);
		cout << s.sym;
	}
}

void displayfood(const position& fp, char sym = '*') {
	color(5);
	gotoRowCol(fp.ri, fp.ci);
	cout << sym;
}

void erasesnake(const Snake& s, char sym = ' ') {
	for (int i = 0; i < s.size; i++) {
		gotoRowCol(s.ps[i].ri, s.ps[i].ci);
		cout << sym;
	}
}

bool validfoodpos(Snake& s, position& fp, int Rows, int Cols) {
	for (int i = 0; i < s.size; i++) {
		if (fp.ri == s.ps[i].ri or fp.ci == s.ps[i].ci)
			return false;
	}
	if (fp.ri <= Rows / 4 or fp.ri >= Rows - Rows / 4 or fp.ci <= Cols / 5 or fp.ci >= Cols - Cols / 5) {
		return false;
	}
	if (fp.ri == Rows / 2 - 5) {
		if (fp.ci >= Cols / 2 - 10 && fp.ci <= Cols / 2 + 10)
			return false;
	}
	if (fp.ci == Cols / 2 + 20) {
		if (fp.ri >= Rows / 2 + 5 && fp.ri <= Rows / 2 + 15)
			return false;
	}
	if (fp.ci == Cols / 2 - 20) {
		if (fp.ri >= Rows / 2 + 5 && fp.ri <= Rows / 2 + 15)
			return false;
	}
	if (fp.ri == Rows / 2 + 12) {
		if (fp.ci >= Cols / 2 - 10 && fp.ci <= Cols / 2 + 10)
			return false;
	}
	return true;
}



void foodmake(Snake& s, position& fp, int Rows, int Cols) {
	do {
		fp.ri = rand() % Rows;
		fp.ci = rand() % Cols;
	} while (validfoodpos(s, fp, Rows, Cols) == false);
}

bool consume(Snake& s, position& fp) {
	if (s.ps[0].ri == fp.ri and s.ps[0].ci == fp.ci)
		return true;
	return false;
}

void incscore(Snake& s) {
	s.score++;
	position* pp;
	pp = new position[s.size + 1];
	for (int i = 0; i < s.size; i++) {
		pp[i] = s.ps[i];
	}
	pp[s.size] = s.ps[s.size - 1];
	s.ps = pp;
	s.size++;
}

void drawline(int p1r, int p1c, int p2r, int p2c, double alpha = 0.01, char sym = -37) {
	int x = 1;
	for (double t = 0; t <= 1; t += alpha) {
		int pr = ceil(p1r * (1 - t) + p2r * t);
		if (p1r == p2r)
			pr = p1r;
		int pc = ceil(p1c * (1 - t) + p2c * t);
		if (p1c == p2c)
			pc = p1c;
		color(x++);
		gotoRowCol(pr, pc);
		cout << sym;
		if (x == 15)
			x = 1;
	}
}
void drawHurdles(int Rows, int Cols) {
	drawline(Rows / 2 - 5, Cols / 2 - 10, Rows / 2 - 5, Cols / 2 + 10);
	drawline(Rows / 2 + 5, Cols / 2 + 20, Rows / 2 + 15, Cols / 2 + 20);
	drawline(Rows / 2 + 7, Cols / 2 - 3, Rows / 2 + 7, Cols / 2 + 1);
	drawline(Rows / 2 + 5, Cols / 2 - 20, Rows / 2 + 15, Cols / 2 - 20);
	drawline(Rows / 2 + 12, Cols / 2 - 10, Rows / 2 + 12, Cols / 2 + 10);
}


void Print_A(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc, cr + 2 * s, cc - 2 * s, 0.01, sym);
	drawline(cr - 2 * s, cc, cr + 2 * s, cc + 2 * s, 0.01, sym);
	drawline(cr, cc - s, cr, cc + s, 0.01, sym);
}

void Print_M(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc - s, cr, cc - s, 0.01, sym);
	drawline(cr - 2 * s, cc + s, cr, cc + s, 0.01, sym);
	drawline(cr - 2 * s, cc + s, cr, cc, 0.01, sym);
	drawline(cr - 2 * s, cc - s, cr, cc, 0.01, sym);
}


void Print_S(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc + s, cr - 2 * s, cc - s, 0.01, sym);
	drawline(cr - 2 * s, cc - s, cr, cc - s, 0.01, sym);
	drawline(cr, cc - s, cr, cc + s, 0.01, sym);
	drawline(cr, cc + s, cr + 2 * s, cc + s, 0.01, sym);
	drawline(cr + 2 * s, cc + s, cr + 2 * s, cc - s, 0.01, sym);
}

void Print_N(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc - s, cr + 2 * s, cc - s, 0.01, sym);
	drawline(cr - 2 * s, cc - s, cr + 2 * s, cc + s, 0.01, sym);
	drawline(cr - 2 * s, cc + s, cr + 2 * s, cc + s, 0.01, sym);
}

void Print_K(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc - s, cr + 2 * s, cc - s, 0.01, sym);
	drawline(cr, cc - s, cr - 2 * s, cc + s, 0.01, sym);
	drawline(cr, cc - s, cr + 2 * s, cc + s, 0.01, sym);
}

void Print_E(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc - s, cr + 2 * s, cc - s, 0.01, sym);
	drawline(cr - 2 * s, cc - s, cr - 2 * s, cc + s, 0.01, sym);
	drawline(cr, cc - s, cr, cc + s, 0.01, sym);
	drawline(cr + 2 * s, cc - s, cr + 2 * s, cc + s, 0.01, sym);
}

void Print_G(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc + s, cr - 2 * s, cc - s, 0.01, sym);
	drawline(cr - 2 * s, cc - s, cr + 2 * s, cc - s, 0.01, sym);
	drawline(cr + 2 * s, cc - s, cr + 2 * s, cc + s, 0.01, sym);
	drawline(cr + 2 * s, cc + s, cr, cc + s, 0.01, sym);
	drawline(cr, cc + s, cr, cc, 0.01, sym);
}

void Print_O(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc - s, cr - 2 * s, cc + s, 0.01, sym);
	drawline(cr + 2 * s, cc - s, cr + 2 * s, cc + s, 0.01, sym);
	drawline(cr - 2 * s, cc - s, cr + 2 * s, cc - s, 0.01, sym);
	drawline(cr - 2 * s, cc + s, cr + 2 * s, cc + s, 0.01, sym);
}

void Print_I(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc - s, cr - 2 * s, cc + s, 0.01, sym);
	drawline(cr + 2 * s, cc - s, cr + 2 * s, cc + s, 0.01, sym);
	drawline(cr - 2 * s, cc, cr + 2 * s, cc, 0.01, sym);
}

void Print_X(int cr, int cc, int s, char sym = -37) {
	drawline(cr - 2 * s, cc - s, cr + 2 * s, cc + s, 0.01, sym);
	drawline(cr - 2 * s, cc + s, cr + 2 * s, cc - s, 0.01, sym);
}

void printsnakeword(int Rows, int Cols) {
	Print_S(Rows / 4, Cols / 8, 4);
	Print_N(Rows / 4, Cols / 8 + 15, 4);
	Print_A(Rows / 4, Cols / 8 + 32, 4);
	Print_K(Rows / 4, Cols / 8 + 50, 4);
	Print_E(Rows / 4, Cols / 7 + 65, 4);
}

void printnokia(int Rows, int Cols) {
	Print_X(Rows / 2 + 5, Cols / 8 + 34, 4);
	Print_N(Rows / 2 + 24, Cols / 8, 4);
	Print_O(Rows / 2 + 24, Cols / 8 + 15, 4);
	Print_K(Rows / 2 + 24, Cols / 8 + 32, 4);
	Print_I(Rows / 2 + 24, Cols / 8 + 47, 4);
	Print_A(Rows / 2 + 24, Cols / 7 + 62, 4);
}




void move(Snake& s, int Rows, int Cols) {
	int topWall = Rows / 4;
	int bottomWall = topWall + static_cast<int>(Rows * 0.75) - 1;
	int leftWall = Cols / 5;
	int rightWall = leftWall + static_cast<int>(Cols * 0.75) - 1;

	for (int i = s.size - 1; i > 0; i--) {
		s.ps[i] = s.ps[i - 1];
	}
	switch (s.direc) {
	case up:
		s.ps[0].ri--;
		if (s.ps[0].ri <= topWall)
			s.ps[0].ri = bottomWall - 1;
		break;
	case down:
		s.ps[0].ri++;
		if (s.ps[0].ri >= bottomWall)
			s.ps[0].ri = topWall + 1;
		break;
	case left:
		s.ps[0].ci--;
		if (s.ps[0].ci <= leftWall)
			s.ps[0].ci = rightWall - 1;
		break;
	case right:
		s.ps[0].ci++;
		if (s.ps[0].ci >= rightWall)
			s.ps[0].ci = leftWall + 1;
		break;
	}
}




void move2(Snake& s, int Rows, int Cols) {
	for (int i = s.size - 1; i > 0; i--) {
		s.ps[i] = s.ps[i - 1];
	}
	switch (s.direc) {
	case up:
		s.ps[0].ri--;
		if (s.ps[0].ri == Rows / 4) {
			s.ps[0].ri = Rows - Rows / 2 + 2;
			s.ps[0].ci = Cols / 5;
			s.direc = right;
		}
		break;
	case down:
		s.ps[0].ri++;
		if (s.ps[0].ri == Rows - Rows / 4 + 8) {
			s.ps[0].ri = Rows - Rows / 2 + 2;
			s.ps[0].ci = Cols - Cols / 5 + 10;
			s.direc = left;
		}
		break;
	case left:
		s.ps[0].ci--;
		if (s.ps[0].ci == Cols / 5) {
			s.ps[0].ri = Rows - Rows / 4 + 10;
			s.ps[0].ci = Cols - Cols / 2 + 5;
			s.direc = up;
		}
		break;
	case right:
		s.ps[0].ci++;
		if (s.ps[0].ci == Cols - Cols / 5 + 11) {
			s.ps[0].ri = Rows / 4;
			s.ps[0].ci = Cols - Cols / 2 + 5;
			s.direc = down;
		}
		break;
	}
}




void init(Snake& s, position& fp, char& sym, int& Rows, int& Cols) {
	Rows = 50, Cols = 80;
	s.sym = -37;
	s.size = 3;
	s.ps = new position[s.size];
	s.ps[0].ri = Rows / 2;
	s.ps[0].ci = Cols / 2 + 1;
	s.ps[1].ri = Rows / 2;
	s.ps[1].ci = Cols / 2;
	s.ps[2].ri = Rows / 2;
	s.ps[2].ci = Cols / 2 - 1;
	s.direc = right;
	s.score = 0;
	s.L = 75, s.R = 77, s.U = 72, s.D = 80;
}



bool isdead(Snake& s, int Rows, int Cols) {
	for (int i = 1; i < s.size; i++) {
		if (s.ps[0].ri == s.ps[i].ri and s.ps[0].ci == s.ps[i].ci)
			return true;
	}
	if (s.ps[0].ri == Rows / 2 - 5) {
		if (s.ps[0].ci >= Cols / 2 - 10 and s.ps[0].ci <= Cols / 2 + 10) {
			return true;
		}
	}
	if (s.ps[0].ci == Cols / 2 + 20) {
		if (s.ps[0].ri >= Rows / 2 + 5 and s.ps[0].ri <= Rows / 2 + 15) {
			return true;
		}
	}
	if (s.ps[0].ri == Rows / 2 + 7) {
		if (s.ps[0].ci >= Cols / 2 - 3 and s.ps[0].ci <= Cols / 2 + 1)
			return true;
	}
	if (s.ps[0].ci == Cols / 2 - 20) {
		if (s.ps[0].ri >= Rows / 2 + 5 && s.ps[0].ri <= Rows / 2 + 15)
			return true;
	}
	if (s.ps[0].ri == Rows / 2 + 12) {
		if (s.ps[0].ci >= Cols / 2 - 10 && s.ps[0].ci <= Cols / 2 + 10)
			return true;
	}
	return false;
}

void changedirec(Snake& s, char press) {
	int newdirec;
	int x = 0;
	switch (press) {
	case 72:
		if (s.direc == 2)
			break;
		newdirec = up;
		x = 1;
		break;
	case 80:
		if (s.direc == 1)
			break;
		newdirec = down;
		x = 1;
		break;
	case 75:
		if (s.direc != 4) {
			newdirec = left;
			x = 1;
			break;
		}
	case 77:
		if (s.direc != 3) {
			newdirec = right;
			x = 1;
			break;
		}
	}
	if (x == 1)
		s.direc = newdirec;
}


void rectangle(int cenr, int cenc, int rows, int cols, char sym = -37) {
	color(3);
	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			if (r == 0 or c == 0 or r == rows - 1 or c == cols - 1) {
				gotoRowCol(r + cenr, c + cenc);
				cout << sym;
			}
		}
	}
}

void rectangle2(int cenr, int cenc, int rows, int cols, char sym = -37) {
	for (int r = 0; r < rows; r++) {
		for (int c = 0; c < cols; c++) {
			if (r == 0 or c == 0 or r == rows - 1 or c == cols - 1) {
				gotoRowCol(r + cenr, c + cenc);
				cout << sym;
			}
		}
	}
}

void rectangle3(int cenr, int cenc, int rows, int cols, char sym = -37) {
	int x = 4;
	for (int r = 0; r < rows; r++) {
		if (r >= 1)
			x = 2;
		if (r == rows - 1)
			x = 9;
		for (int c = 0; c < cols; c++) {
			if (r == 0 or c == 0 or r == rows - 1 or c == cols - 1) {
				color(x);
				gotoRowCol(r + cenr, c + cenc);
				cout << sym;
			}
		}
	}
}


void scoreprint(Snake& s, int Rows, int Cols) {
	color(14);
	gotoRowCol(Rows + 5, Cols / 2 - 2);
	cout << "YOUR SCORE = " << s.score;
}

void ending(Snake& s, int Rows, int Cols) {
	Sleep(1000);
	system("cls");
	color(9);
	rectangle2(Rows / 2 - 3, Cols / 2 - 5, Rows / 2 - 18, Cols / 2 - 25);
	gotoRowCol(Rows / 2, Cols / 2 - 3);
	cout << "GAME OVER :(";
	gotoRowCol(Rows / 2 + 8, Cols / 2 - 4);
	color(14);
	cout << "YOUR SCORE = " << s.score;
}

int main() {
	srand(time(0));
	hideConsoleCursor();
	Snake s;
	position fp;
	char sym;
	int Rows, Cols;
	init(s, fp, sym, Rows, Cols);
	printsnakeword(Rows, Cols);
	printnokia(Rows, Cols);
	rectangle3(Rows / 2 - 2, Cols / 8 + 45, Rows / 2 - 10, Cols / 2 - 10);
	rectangle3(Rows / 2 - 2, Cols / 8 - 5, Rows / 2 - 10, Cols / 2 - 10);
	gotoRowCol(Rows / 2 - 2 + ((Rows / 2 - 10) / 2), Cols / 8 - 5 + ((Cols / 2 - 10) / 2) - 10);
	color(4);
	cout << "CLICK HERE TO PLAY";
	gotoRowCol(Rows / 2 - 2 + ((Rows / 2 - 10) / 2), Cols / 8 + 45 + ((Cols / 2 - 10) / 2) - 10);
	color(4);
	cout << "CLICK HERE TO PLAY";
	int posr, posc;
	do {
		getRowColbyLeftClick(posr, posc);
		if (posr > Rows / 2 - 2 and posr < Rows / 2 - 10 + Rows / 2 - 2 and posc > Cols / 8 - 5 and posc < Cols / 8 - 5 + Cols / 2 - 10)
			break;
	} while (posr < Rows / 2 - 2 or posr > Rows / 2 - 10 + Rows / 2 - 2 or posc < Cols / 8 + 45 or posc > Cols / 8 + 45 + Cols / 2 - 10);
	system("cls");
	rectangle(Rows / 4, Cols / 5, Rows * 0.75, Cols * 0.75);
	color(13);
	rectangle2(Rows + 3, Cols / 2 - 5, Rows / 2 - 20, Cols / 2 - 20);
	displaysnake(s);
	foodmake(s, fp, Rows, Cols);
	displayfood(fp);
	while (true) {
		if (_kbhit()) {
			char press = _getch();
			if (press == -32) {
				press = _getch();
				changedirec(s, press);
			}
		}
		erasesnake(s);
		move(s, Rows, Cols);
		drawHurdles(Rows, Cols);
		displaysnake(s);
		if (consume(s, fp)) {
			incscore(s);
			foodmake(s, fp, Rows, Cols);
			displayfood(fp);
		}
		scoreprint(s, Rows, Cols);
		rectangle(Rows / 4, Cols / 5, Rows * 0.75, Cols * 0.75);
		if (isdead(s, Rows, Cols)) {
			ending(s, Rows, Cols);
			break;
		}
		Sleep(50);
	}
	delete[] s.ps;
	_getch();
	return 0;
}