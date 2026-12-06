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

set<int> all;
map<int, set<int>> data;

void readInput(const string &fileName)
{
	all.clear();
	data.clear();

	ReadFile inf(fileName);
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		vector<string> ll;
		Utils::tokenize(ss, "-,", ll);

		int id = std::stoi(ll[0]);
		if(data.count(id) == 0)
		{
			set<int> st;
			data[id] = st;
		}
		all.insert(id);

		for(int i = 1; i < ll.size(); i++)
		{
			int ii = std::stoi(ll[i]);
			all.insert(ii);
			data[id].insert(ii);

			if(data.count(ii) == 1)
				data[ii].insert(id);
			else
			{
				set<int> s2;
				s2.insert(id);
				data[ii] = s2;
			}
		}
	}
	inf.close();
}

void printDebug()
{
	for(int id : all)
	{
		cout << id << " : ";
		for(int ii : data[id])
			cout << ii << " ";
		cout << endl;
	}
}

void printSet(int i)
{
	cout << "set " << i << " : ";
	for(int ii : data[i])
		cout << ii << " ";
	cout << endl;
}

set<int> getRemainingNeighbors(int id, int leftNeighbor)
{
	set<int> ret;
	for(int n : data[id])
	{
		if(n != leftNeighbor)
			ret.insert(n);
	}
	return ret;
}

set<int> getRemainingNeighbors(int id, int n1, int n2)
{
	set<int> ret;
	for(int n : data[id])
	{
		if(n != n1 && n != n2)
			ret.insert(n);
	}
	return ret;
}

void part1()
{
	//remove edges until only 1 thing remains
	//edge = any thing with < 4 neighbors
	while(all.size() > 1)
	{
		set<int> remove;
		for(int id : all)
		{
			if(data[id].size() == 4) continue;
			remove.insert(id);
		}
		for(int id : remove)
		{
			all.erase(id);
			data.erase(id);
		}
		for(int id : all)
		{
			for(int r : remove)
				data[id].erase(r);
		}
	}

	int answer1 = *all.begin();
	cout << "PART1 answer = " << answer1 << endl;
}

string pad(int i)
{
	string ss = std::to_string(i);
	while(ss.length() < 4)
		ss = " " + ss;
	return ss;
}

void part2()
{
	int grid[41][41] = {0};

	//get id of 4 corners
	cout << "CORNERS:" << endl;
	set<int> corners;
	for(int id : all)
	{
		if(data[id].size() != 2) continue;
		cout << " " << id << endl;
		corners.insert(id);
	}
	cout << endl;
	//122 148 751 1323

	//i tried all four corners as the top/left and which neighbor to put to the
	// right or below until the orientation of ids 1,2, and 3 were correct
	grid[0][0] = 751;
	bool first = true;
	for(int i : data[751])
	{
		if(first)
		{
			grid[1][0] = i;
			first = false;
		}
		else
			grid[0][1] = i;
	}

	int row = 0;
	int col = 1;

	while(col < 40)
	{
		set<int> t = getRemainingNeighbors(grid[row][col], grid[row][col-1]);
		for(int d : t)
		{
			int sz = data[d].size();
			if(sz == 2 || sz == 3)
			{
				col++;
				grid[0][col] = d;
				break;
			}
		}
	}

	/////

	while(row < 40)
	{
		row++;
		int need1 = grid[row][0];
		int need2 = grid[row-1][1];
		set<int> t = getRemainingNeighbors(grid[row][0], grid[row-1][0]);
		for(int d : t)
		{
			if(data[d].count(need1) == 1 && data[d].count(need2) == 1)
				grid[row][1] = d;
			else
				grid[row+1][0] = d;
		}

		col = 1;
		while(col < 40)
		{
			need1 = grid[row-1][col+1];
			need2 = grid[row][col];
			t = getRemainingNeighbors(grid[row][col], grid[row][col-1], grid[row-1][col]);
			for(int d : t)
			{
				if(data[d].count(need1) == 1 && data[d].count(need2) == 1)
				{
					col++;
					grid[row][col] = d;
					break;
				}
			}
		}
	}

	for(int r = 0; r < 41; r++)
	{
		for(int c = 0; c < 41; c++)
			cout << pad(grid[r][c]) << " ";
		cout << endl;
	}

	int diff_c = 30;
	int diff_r = 47;
	int answer_r = 0;
	int answer_c = 0;
	for(int r = 0; r < 41; r++)
	{
		for(int c = 0; c < 41; c++)
		{
			if(grid[r][c] == 1)
			{
				diff_r -= r;
				diff_c -= c;
			}
			if(grid[r][c] == 2026)
			{
				answer_r = r;
				answer_c = c;
			}
		}
	}
	answer_r += diff_r;
	answer_c += diff_c;

	cout << "PART2 answer = " << answer_r << "," << answer_c << endl;
}

int main()
{
	readInput("test_input.txt");
	part1();
	readInput("input.txt");
	part1();
	readInput("input.txt");
	part2();
	return 0;
}
