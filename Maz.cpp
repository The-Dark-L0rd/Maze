#include<iostream>
#include<vector>
#include<algorithm>
#include<random>
#include<stack>
/////////////////////////////////////////////////////////////////////
using namespace std;
int maze_size;
int number;
int sw = 1;
vector<vector<int>> board;
vector<vector<int>> board2;
vector<vector<int>> visit;
vector<pair<int, int>>vv;
////////////////////////////////////////////////////////////////////
void dfs(int startI, int startJ);
void wall();
/// ////////////////////////////////////////////////////////////////
int main()
{
	cout << "ENTER MAZE SIZE: ";
	cin >> maze_size;

	number = maze_size * 2 + 1;
	board = vector<vector<int>>(number, vector<int>(number, 0));
	board2 = vector<vector<int>>(number, vector<int>(number, 0));
	visit = vector<vector<int>>(number, vector<int>(number, 0));

	for (int i = 0;i < maze_size;i++)
		for (int j = 0;j < maze_size;j++)
			board[i * 2 + 1][j * 2 + 1] = 1;

	dfs(0, 0);
	wall();
	for (int i = 0;i < number;i++){
		for (int j = 0;j < number;j++)
			cout<<board[i][j];
		cout << endl;
	}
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