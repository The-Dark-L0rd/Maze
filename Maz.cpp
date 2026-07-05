/////////////////////////////////////////////////// **LIBRARY** //////////////////////////////////////////////////////////////
#include<iostream>
#include<vector>
#include<algorithm>
#include<random>
#include<stack>
#include<conio.h>
#include<queue>
/////////////////////////////////////////////////// **GLOBAL VARIABLES** //////////////////////////////////////////////////////////////
using namespace std;
int maze_size;
int number;
int sw = 1 , o=1 , oo=0;
vector<vector<int>> board;
vector<vector<int>> board2;
vector<vector<int>> visit;
vector<pair<int, int>>vv;
vector<pair<int, int>> path;
/////////////////////////////////////////////////// **FFD** //////////////////////////////////////////////////////////////
void dfs(int startI, int startJ);
void wall();
void print();
void input();
void game();
bool win();
bool canReachExit(int si, int sj);
void showHelp();
void printCreator();
bool lose();
void resetToStart();
/////////////////////////////////////////////////// **COLOR** //////////////////////////////////////////////////////////////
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
string END     = "\x1B[0m" ;
/////////////////////////////////////////////////// **MAIN** //////////////////////////////////////////////////////////////
int main()
{
	while (true)
	{
		sw = 1;
		o = 1;
		oo = 0;

		printCreator();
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

		path.clear();
		path.push_back({ o, oo });

		dfs(0, 0);
		wall();
		print();

		game();
	
		char choice;

		cout <<RED<< "\n\n\t\tPlay Again? (Y/N): "<<END;
		cin >> choice;
		system("cls");
		if (choice != 'Y' && choice != 'y')
			break;
	}
	return 0;
}
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
//											      FUNCTIONs															 //
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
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
		for (auto& p : v) stk.push(p);
	}
}
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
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
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
void print()
{
	system("cls");
	for (int i = 0; i < number; i++) {
		for (int j = 0; j < number; j++) {
			switch (board[i][j]) {
			case 0: cout << GREEN  << char(219) << char(219) << END; break; 
			case 1: cout << "  "                                   ; break; 
			case 2: cout << PUROLE << char(219) << char(219) << END; break; 
			case 3: cout << Bgreen << char(178) << char(178) << END; break; 
			case 4: cout << Bred   << char(178) << char(178) << END; break; 
			case 5: cout << CYAN   << char(178) << char(178) << END; break;
			case 6: cout << Bblue  << char(176) << char(176) << END; break;
			}
		}
		cout << "\n";
	}
	cout << YELLOW << "\nMOVE: "<< BLUE << "[W A S D]\n"
		 << YELLOW << "HELP: "  << BLUE << "[SPACE]" << END << "\n"
	     << YELLOW << "UNDO: " << BLUE << "[ U ]" << END << "\n";
}
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
bool win()
{
	if (board[maze_size*2-1][maze_size*2]==2)
		return 1;
	return 0;
}
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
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
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
void game()
{
	while (1)
	{
		if (win())
		{
			cout << GREEN << "\n\t\tYOU WON!!" << END;
			break;
		}
		if (lose())
		{
			print();

			cout << RED
				<< "\n\n\t\tYOU LOST!!\n"
				<< END;

			break;
		}
		if (_kbhit())
		{
			char c = _getch();

			if (c == 'u' || c == 'U')
			{
				resetToStart();
				continue;
			}

			if (c == ' ')
			{
				showHelp();
				continue;
			}

			if (c == 'd' || c == 'D')
			{
				int oldo = o, oldoo = oo;
				oo++;
				if (board[o][oo] == 1)
				{
					board[o][oo] = 2;
					board[oldo][oldoo] = 6;
					path.push_back({ o, oo });
					print();
				}
				else
					oo--;
			}
			else if (c == 'a' || c == 'A')
			{
				int oldo = o, oldoo = oo;
				oo--;
				if (board[o][oo] == 1)
				{
					board[o][oo] = 2;
					board[oldo][oldoo] = 6;
					path.push_back({ o, oo });
					print();
				}
				else
					oo++;
			}
			else if (c == 's' || c == 'S')
			{
				int oldo = o, oldoo = oo;
				o++;
				if (board[o][oo] == 1)
				{
					board[o][oo] = 2;
					board[oldo][oldoo] = 6;
					path.push_back({ o, oo });
					print();
				}
				else
					o--;
			}
			else if (c == 'w' || c == 'W')
			{
				int oldo = o, oldoo = oo;
				o--;
				if (board[o][oo] == 1)
				{
					board[o][oo] = 2;
					board[oldo][oldoo] = 6;
					path.push_back({ o, oo });
					print();
				}
				else
					o++;
			}
		}
	}
}
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
bool canReachExit(int si, int sj)
{
	int gi = maze_size * 2 - 1;
	int gj = maze_size * 2;

	if (si == gi && sj == gj) return true;

	vector<vector<bool>> seen(number, vector<bool>(number, false));
	queue<pair<int, int>> q;
	q.push({ si, sj });
	seen[si][sj] = true;

	const int di[] = { -1, 1,  0, 0 };
	const int dj[] = { 0, 0, -1, 1 };

	while (!q.empty())
	{
		auto [ci, cj] = q.front(); q.pop();
		if (ci == gi && cj == gj) return true;

		for (int d = 0; d < 4; d++) {
			int ni = ci + di[d];
			int nj = cj + dj[d];
			if (ni < 0 || ni >= number || nj < 0 || nj >= number) continue;
			if (seen[ni][nj]) continue;
			if (board[ni][nj] == 0 || board[ni][nj] == 2) continue;
			seen[ni][nj] = true;
			q.push({ ni, nj });
		}
	}
	return false;
}
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
void showHelp()
{
	const int di[] = { -1,  1, 0,  0 };
	const int dj[] = { 0,  0,-1,  1 };
	const char* lbl[] = { "  W | UP    ", "  S | DOWN  ", "  A | LEFT  ", "  D | RIGHT " };

	int ni_arr[4], nj_arr[4];
	int status[4] = {};


	for (int d = 0; d < 4; d++) {
		ni_arr[d] = o + di[d];
		nj_arr[d] = oo + dj[d];
		int ni = ni_arr[d], nj = nj_arr[d];


		if (ni < 0 || ni >= number || nj < 0 || nj >= number || board[ni][nj] == 0) {
			status[d] = 0; continue;
		}

		if (board[ni][nj] == 2) {
			status[d] = 3; continue;
		}

		status[d] = canReachExit(ni, nj) ? 1 : 2;
	}


	vector<pair<int, int>> marked;
	vector<int>            origVals;

	for (int d = 0; d < 4; d++) {
		if (status[d] == 0) continue;
		int ni = ni_arr[d], nj = nj_arr[d];
		origVals.push_back(board[ni][nj]);
		marked.push_back({ ni, nj });
		if (status[d] == 1)      board[ni][nj] = 3;
		else if (status[d] == 2) board[ni][nj] = 4;
		else                     board[ni][nj] = 5;
	}

	system("cls");
	for (int i = 0; i < number; i++) {
		for (int j = 0; j < number; j++) {
			switch (board[i][j]) {
			case 0: cout << GREEN << char(219) << char(219) << END; break;
			case 1: cout << "  ";                                   break;
			case 2: cout << RED   << char(219) << char(219) << END; break;
			case 3: cout << Bgreen<< char(178) << char(178) << END; break;
			case 4: cout << Bred  << char(178) << char(178) << END; break;
			case 5: cout << CYAN  << char(178) << char(178) << END; break;
			case 6: cout << "  "                                  ; break;
			}
		}
		cout << "\n";
	}

	cout << "\n" << YELLOW << "  ========== HELP ==========" << END << "\n";
	for (int d = 0; d < 4; d++) {
		cout << "  " << CYAN << lbl[d] << END << ": ";
		switch (status[d]) {
		case 0: cout << WHITE << "WALL";            break;
		case 1: cout << Bgreen << "RIGHT PATH";     break;
		case 2: cout << Bred << "DEAD END";         break;
		}
		cout << END << "\n";
	}
	cout << YELLOW << "  ==========================" << END;
	cout << Byellow << "\n\n  [PRESS ANY KEY TO CONTINIE]\n" << END;

	while (!_kbhit());
	_getch();

	for (int i = 0; i < (int)marked.size(); i++)
		board[marked[i].first][marked[i].second] = origVals[i];

	print();
}
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
void printCreator()
{
    cout << GREEN << "\t\t" << char(201);
    for (int i = 0; i < 40; i++) cout << char(205);
    cout << char(187) << "\n";

    cout << "\t\t" << char(186) << "\t\t";

    cout << RED << "DARK LORD";

    cout << GREEN << "\t\t "
         << char(186) << "\n";

    cout << "\t\t" << char(186)
         << "\t\t\t\t\t "
         << char(186) << "\n";

    cout << "\t\t" << char(186)
         << " GitHub:";

    cout << RED << "https://github.com/The-Dark-L0rd";

    cout << GREEN;

    // پر کردن فاصله تا انتهای کادر
    int len = 33; // طول تقریبی متن بالا
    for (int i = 0; i < 40 - 9 - len; i++)
        cout << ' ';

    cout << char(186) << "\n";

    cout << "\t\t" << char(200);
    for (int i = 0; i < 40; i++) cout << char(205);
    cout << char(188) << "\n\n\n" << END;
}
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
bool lose()
{
	int cnt = 0;

	const int di[] = { -1, 1, 0, 0 };
	const int dj[] = { 0, 0, -1, 1 };

	for (int k = 0; k < 4; k++)
	{
		int ni = o + di[k];
		int nj = oo + dj[k];

		if (ni < 0 || ni >= number ||
			nj < 0 || nj >= number)
			continue;

		if (board[ni][nj] == 1)
			cnt++;
	}

	return cnt == 0;
}
/////////////////////////////////////////////////// **** //////////////////////////////////////////////////////////////
void resetToStart()
{
	for (auto& p : path)
	{
		if (board[p.first][p.second] == 6 ||
			board[p.first][p.second] == 2)
		{
			board[p.first][p.second] = 1;
		}
	}

	o = 1;
	oo = 0;

	board[o][oo] = 2;

	path.clear();
	path.push_back({ o, oo });

	print();
}