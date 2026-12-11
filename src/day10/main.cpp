#include<algorithm>
#include<climits>
#include<cinttypes>
#include<cmath>
#include<iostream>
#include<map>
#include<queue>
#include<set>
#include<string>
#include<vector>
#include<regex>
#include<format>
#include"ReadFile.h"
#include"Utils.h"

using std::cout;
using std::endl;
using std::map;
using std::queue;
using std::set;
using std::string;
using std::vector;

typedef unsigned long long ull;

class Cell
{
public:
	Cell(char cha, int ra, int ca) : ch(cha), r(ra), c(ca) { val = -1; }
	void print() { cout << ch << ": " << r << "," << c << " " << val << endl; }
	bool isPath() { return (val < 0 && ch == '.'); }
	void print2();
	char ch;
	int r, c, val;
};

void Cell::print2()
{
	if(val > 0)
		cout << val;
	else
		cout << ch;
}

int dcnt = 0;
vector<string> data[5];

void readInput(const string &fileName)
{
	for(int i = 0; i < 5; i++)
		data[i].clear();
	dcnt = 0;
	ReadFile inf(fileName);
	string s;
	while(inf.readLine(s))
	{
		if(s.empty()) { dcnt++; continue; }
		data[dcnt].push_back(s);
	}
	inf.close();
}

int w, h;
vector<vector<Cell>> g;

void print()
{
	for(int r = 0; r < h; r++)
	{
		for(int c = 0; c < w; c++)
			g[r][c].print2();
		cout << endl;
	}
	cout << endl;
}

void findRobots(vector<Cell *> &rr)
{
	for(int r = 0; r < h; r++)
		for(int c = 0; c < w; c++)
			if(g[r][c].ch == '@')
				rr.push_back(&g[r][c]);
}

bool isPath(int r, int c) { return g[r][c].isPath(); }

void part1()
{
	ull answer1 = 1;

	for(int d = 0; d < dcnt; d++)
	{
		w = data[d].at(0).length();
		h = data[d].size();
		//cout << w << " " << h << endl;

		g.clear();
		for(int r = 0; r < h; r++)
		{
			g.push_back(vector<Cell>());
			for(int c = 0; c < w; c++)
			{
				Cell cc(data[d].at(r).at(c), r, c);
				g[r].push_back(cc);
			}
		}
		print();

		vector<Cell *> robots;
		findRobots(robots);
		for(Cell *rbt : robots)
		{
			rbt->val = 0;
			//rbt->print();

			vector<Cell *> todo;
			if(isPath(rbt->r-1, rbt->c)) { todo.push_back(&g[rbt->r-1][rbt->c]); g[rbt->r-1][rbt->c].val = 1; }
			if(isPath(rbt->r+1, rbt->c)) { todo.push_back(&g[rbt->r+1][rbt->c]); g[rbt->r+1][rbt->c].val = 1; }
			if(isPath(rbt->r, rbt->c-1)) { todo.push_back(&g[rbt->r][rbt->c-1]); g[rbt->r][rbt->c-1].val = 1; }
			if(isPath(rbt->r, rbt->c+1)) { todo.push_back(&g[rbt->r][rbt->c+1]); g[rbt->r][rbt->c+1].val = 1; }

			//print();

			while(!todo.empty())
			{
				Cell *p = todo.at(0);
				int nval = p->val + 1;

				if(isPath(p->r-1, p->c)) { todo.push_back(&g[p->r-1][p->c]); g[p->r-1][p->c].val = nval; }
				if(isPath(p->r+1, p->c)) { todo.push_back(&g[p->r+1][p->c]); g[p->r+1][p->c].val = nval; }
				if(isPath(p->r, p->c-1)) { todo.push_back(&g[p->r][p->c-1]); g[p->r][p->c-1].val = nval; }
				if(isPath(p->r, p->c+1)) { todo.push_back(&g[p->r][p->c+1]); g[p->r][p->c+1].val = nval; }

				todo.erase(todo.begin());
				//print();
			}
		}

		ull ans = 0;
		for(int r = 0; r < h; r++)
		{
			for(int c = 0; c < w; c++)
			{
				if(g[r][c].ch == 'S')
				{
					int cnt = std::numeric_limits<int>::max();
					int val;
					val = g[r+1][c].val; if(val >= 0 && val < cnt) cnt = val;
					val = g[r-1][c].val; if(val >= 0 && val < cnt) cnt = val;
					val = g[r][c+1].val; if(val >= 0 && val < cnt) cnt = val;
					val = g[r][c-1].val; if(val >= 0 && val < cnt) cnt = val;
					cnt++;
					cout << "cnt: " << cnt << endl;
					ans += cnt;
				}
			}
		}

		answer1 *= ans;
		cout << endl;
	}

	cout << "PART1 answer = " << answer1 << endl;
}

void part2()
{
	//cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	//readInput("test_input.txt");
	readInput("input.txt");
	part1();
	return 0;
}
