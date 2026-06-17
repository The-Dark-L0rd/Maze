#include<iostream>
#include<vector>
#include<algorithm>
#include<random>
#include<stack>
#include<conio.h>
/////////////////////////////////////////////////////////////////////
using namespace std;
int maze_size;
int number;
int sw = 1 , o=1 , oo=0;
vector<vector<int>> board;
vector<vector<int>> board2;
vector<vector<int>> visit;
vector<pair<int, int>>vv;
////////////////////////////////////////////////////////////////////
void dfs(int startI, int startJ);
void wall();
void print();
void input();
void game();
bool win();
////////////////////////////////////////////////////////////////////
string black   = "\x1B[30m";
string Bblue   = "\x1B[94m";
string Bgreen  = "\x1B[92m";
string Bred    = "\x1B[91m";
string Byellow = "\x1B[93m";
string WHITE   = "\x1B[37m";
string BLUE    = "\x1B[34m";
string GREEN   = "\x1B[32m";
string RED     = "\x1B[31m";
string YELLOW  = "\x1B[33m";
string PUROLE  = "\x1B[35m";
string CYAN    = "\x1B[36m";
string END     = "\x1B[0m";
/// ////////////////////////////////////////////////////////////////
int main()
{
	input();

	number = maze_size * 2 + 1;
	board = vector<vector<int>>(number, vector<int>(number, 0));
	board2 = vector<vector<int>>(number, vector<int>(number, 0));
	visit = vector<vector<int>>(number, vector<int>(number, 0));
	
	for (int i = 0;i < maze_size;i++)
		for (int j = 0;j < maze_size;j++)
			board[i * 2 + 1][j * 2 + 1] = 1;

	board[o][oo] = 2;
	board[maze_size * 2 - 1][maze_size * 2] = 1;

	dfs(0, 0);
	wall();
	print();
	game();

	cout << GREEN << "\n\t\tYOU WON!!"<<END;
	return 0;
}
///////////////////////////////////////////////////////////////////////////////
void dfs(int startI, int startJ)
{
	mt19937 rng(random_device{}());
	stack<pair<int, int>> stk;
	stk.push({ startI, startJ });

	while (!stk.empty())
	{
		auto [i, j] = stk.top();

		if (visit[i][j]) {
			stk.pop();
			continue;
		}

		visit[i][j]++;
		board2[i][j] = sw++;

		vector<pair<int, int>> v;
		if (i + 1 < maze_size && !visit[i + 1][j]) v.push_back({ i + 1, j });
		if (i - 1 > -1 && !visit[i - 1][j]) v.push_back({ i - 1, j });
		if (j + 1 < maze_size && !visit[i][j + 1]) v.push_back({ i, j + 1 });
		if (j - 1 > -1 && !visit[i][j - 1]) v.push_back({ i, j - 1 });

		shuffle(v.begin(), v.end(), rng);


		stk.pop();
		for (auto& p : v)
			stk.push(p);
	}
}
////////////////////////////////////////////////////////////////////////////////
void wall()
{
	while (1)
	{
		int maxVal = 0, ii = 0, jj = 0;
		for (int i = 0; i < maze_size; i++)
			for (int j = 0; j < maze_size; j++)
				if (maxVal < board2[i][j]) {
					maxVal = board2[i][j];
					ii = i; jj = j;
				}

		if (maxVal == 0) return;

		int best = 0, r = 0, c = 0;
		if (ii + 1 < maze_size && best < board2[ii + 1][jj]) { best = board2[ii + 1][jj]; r = ii + 1; c = jj; }
		if (ii - 1 > -1 && best < board2[ii - 1][jj]) { best = board2[ii - 1][jj]; r = ii - 1; c = jj; }
		if (jj + 1 < maze_size && best < board2[ii][jj + 1]) { best = board2[ii][jj + 1]; r = ii; c = jj + 1; }
		if (jj - 1 > -1 && best < board2[ii][jj - 1]) { best = board2[ii][jj - 1]; r = ii; c = jj - 1; }

		board2[ii][jj] = 0;
		ii = ii * 2 + 1; jj = jj * 2 + 1;
		r = r * 2 + 1;  c = c * 2 + 1;
		board[(ii + r) / 2][(jj + c) / 2] = 1;
		board[r][c] = 1;
	}
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void print()
{
	system("cls");
	for (int i = 0;i < number;i++) {
		for (int j = 0;j < number;j++)
		{
			if (board[i][j] == 0)
				cout << GREEN << char(219) << char(219) << END;
			else if (board[i][j] == 2)
				cout << RED << char(219) << char(219) << END;
			else
				cout << "  ";
		}
		cout << endl;
	}
}
///////////////////////////////////////////////////////////////////////////
bool win()
{
	if (board[maze_size*2-1][maze_size*2]==2)
		return 1;
	return 0;
}
////////////////////////////////////////////////////////////////////////////
void input()
{
	cout << "ENTER MAZE SIZE: ";
	cin >> maze_size;
	while (cin.fail() || maze_size <= 0)
	{
		cin.clear();
		cin.ignore(10000, '\n');
		cout << "INVALID. ENTER A POSITIVE NUMBER: ";
		cin >> maze_size;
	}
}
//////////////////////////////////////////////////////////////////////////////////
void game()
{
	while (1)
	{
		if (win())break;
		if (_kbhit())
		{
			char c = _getch();
			if (c == 'd' || c == 'D')
			{
				oo++;
				if (board[o][oo] == 1)
				{
					board[o][oo] = 2;
					print();
				}
				else if (board[o][oo] == 2)
				{
					board[o][--oo] = 1;
					oo++;
					print();
				}
				else
					oo--;
			}
			else if (c == 'a' || c == 'A')
			{
				oo--;
				if (board[o][oo] == 1)
				{
					board[o][oo] = 2;
					print();
				}
				else if (board[o][oo] == 2)
				{
					board[o][++oo] = 1;
					oo--;
					print();
				}
				else
					oo++;
			}
			else if (c == 's' || c == 'S')
			{
				o++;
				if (board[o][oo] == 1)
				{
					board[o][oo] = 2;
					print();
				}
				else if (board[o][oo] == 2)
				{
					board[--o][oo] = 1;
					o++;
					print();
				}
				else
					o--;
			}
			else if (c == 'w' || c == 'W')
			{
				o--;
				if (board[o][oo] == 1)
				{
					board[o][oo] = 2;
					print();
				}
				else if (board[o][oo] == 2)
				{
					board[++o][oo] = 1;
					o--;
					print();
				}
				else
					o++;
			}
		}
	}
}