#include<iostream>
#include<vector>
#include<algorithm>
#include<random>
/////////////////////////////////////////////////////////////////////
using namespace std;
int maze_size;
int number;
vector<vector<int>> board;
vector<vector<int>> board2;
vector<vector<int>> visit;
vector<pair<int, int>>vv;
////////////////////////////////////////////////////////////////////
void dfs(int, int);
/// ////////////////////////////////////////////////////////////////
int main()
{
	srand(time(0));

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
	for (int i = 0; i < vv.size();i++)
		cout << vv[i].first << " " << vv[i].second << endl;
	return 0;
}
///////////////////////////////////////////////////////////////////////////////
void dfs(int i, int j)
{
	if (visit[i][j]) return;
	vv.push_back(make_pair(i, j));
	visit[i][j]++;
	board2[i][j] = 1;
	vector<pair<int, int>>v;
	if (i + 1 < number && !visit[i + 1][j])v.push_back(make_pair(i + 1, j));
	if (i - 1 > -1 && !visit[i - 1][j])v.push_back(make_pair(i - 1, j));
	if (j + 1 < number && !visit[i][j + 1])v.push_back(make_pair(i , j + 1));
	if (j - 1 > -1 && !visit[i][j - 1])v.push_back(make_pair(i, j - 1));
	shuffle(v.begin(), v.end(), mt19937(random_device()()));
	for (int ii = 0; ii < v.size(); ii++)
		dfs(v[ii].first, v[ii].second);
	return;
}