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

int w = 0;
int h = 0;
vector<string> g;

void readInput(const string &fileName)
{
	w = 0;
	h = 0;
	g.clear();

	ReadFile inf(fileName);
	string s;
	while(inf.readLine(s))
	{
		if(s.empty()) continue;
		g.push_back(s);
	}
	inf.close();

	w = g[0].length() - 1;
	h = g.size() - 1;
}

void print()
{
	for(int r = 0; r <= h; r++)
	{
		for(int c = 0; c <= w; c++)
			cout << g[r][c];
		cout << endl;
	}
	cout << endl;
}

void check1()
{
	vector<string> ll = {
		"F-7#F7", "L.....", "F..JF.",
		"L..7..", "F.....", "L-J#LJ"
	};
	if(g == ll)
		cout << "CORRECT" << endl << endl;
	else
		cout << "WRONG" << endl << endl;
}

void check2()
{
	vector<string> ll = {
		"F7F-.....7", "|||F..|L..", "..||FJL-..", "...LJF-..J", "L..7#L..-7",
		"F..JF-.F7|", "|F7#L..|||", "|||F...JLJ", "||||..---7", "LJLJL----J"
	};
	if(g == ll)
		cout << "CORRECT" << endl;
	else
		cout << "WRONG" << endl;
}

ull calcScore()
{
	ull ii = 0;
	for(int r = 0; r <= h; r++)
	{
		for(int c = 0; c <= w; c++)
		{
			ull i = 0;
			if(g[r][c] == '|') i = 2;
			else if(g[r][c] == '-') i = 3;
			else if(g[r][c] == 'F') i = 5;
			else if(g[r][c] == '7') i = 7;
			else if(g[r][c] == 'L') i = 11;
			else if(g[r][c] == 'J') i = 13;
			i *= 1 + r + (c * 1000);
			ii += i;
		}
	}
	return ii;
}

bool is(int r, int c, char ch)
{
	if(r < 0 || r > h || c < 0 || c > w) return false;
	if(g[r][c] == ch) return true;
	return false;
}

bool isObs(int r, int c)
{
	if(r < 0 || r > h || c < 0 || c > w) return true;
	if(g[r][c] == '#') return true;
	return false;
}

bool isVer(int r, int c) { return is(r,c,'|'); }
bool isHor(int r, int c) { return is(r,c,'-'); }
bool isDot(int r, int c) { return is(r,c,'.'); }
bool isF(int r, int c) { return is(r,c,'F'); }
bool is7(int r, int c) { return is(r,c,'7'); }
bool isL(int r, int c) { return is(r,c,'L'); }
bool isJ(int r, int c) { return is(r,c,'J'); }

bool hasS(int r, int c) { if(isVer(r,c) || isF(r,c) || is7(r,c)) return true; return false; }
bool hasN(int r, int c) { if(isVer(r,c) || isL(r,c) || isJ(r,c)) return true; return false; }
bool hasE(int r, int c) { if(isHor(r,c) || isF(r,c) || isL(r,c)) return true; return false; }
bool hasW(int r, int c) { if(isHor(r,c) || is7(r,c) || isJ(r,c)) return true; return false; }

void part1()
{
	while(true)
	{
		bool fnd = false;
		for(int r = 0; r <= h; r++)
		{
			for(int c = 0; c <= w; c++)
			{
				if(!isDot(r,c)) continue;

				if(hasS(r-1,c) && hasN(r+1,c)) { g[r][c] = '|'; fnd = true; }
				if(hasW(r,c+1) && hasE(r,c-1)) { g[r][c] = '-'; fnd = true; }
				if(hasE(r,c-1) && hasN(r+1,c)) { g[r][c] = '7'; fnd = true; }
				if(hasW(r,c+1) && hasN(r+1,c)) { g[r][c] = 'F'; fnd = true; }
				if(hasW(r,c+1) && hasS(r-1,c)) { g[r][c] = 'L'; fnd = true; }
				if(hasE(r,c-1) && hasS(r-1,c)) { g[r][c] = 'J'; fnd = true; }

				if((!isDot(r,c-1) && !hasE(r,c-1)) && (!isDot(r,c+1) && !hasW(r,c+1))) { g[r][c] = '|'; fnd = true; }
				if((!isDot(r-1,c) && !hasS(r-1,c)) && (!isDot(r+1,c) && !hasN(r+1,c))) { g[r][c] = '-'; fnd = true; }

				//corners
				if((hasE(r,c-1) || isDot(r,c-1)) && (hasN(r+1,c) || isDot(r+1,c)) && (!hasW(r,c+1) && !isDot(r,c+1)) && (!hasS(r-1,c) && !isDot(r-1,c))) { g[r][c] = '7'; fnd = true; }
				if((hasW(r,c+1) || isDot(r,c+1)) && (hasN(r+1,c) || isDot(r+1,c)) && (!hasE(r,c-1) && !isDot(r,c-1)) && (!hasS(r-1,c) && !isDot(r-1,c))) { g[r][c] = 'F'; fnd = true; }
				if((hasW(r,c+1) || isDot(r,c+1)) && (hasS(r-1,c) || isDot(r-1,c)) && (!hasN(r+1,c) && !isDot(r+1,c)) && (!hasE(r,c-1) && !isDot(r,c-1))) { g[r][c] = 'L'; fnd = true; }
				if((hasE(r,c-1) || isDot(r,c-1)) && (hasS(r-1,c) || isDot(r-1,c)) && (!hasN(r+1,c) && !isDot(r+1,c)) && (!hasW(r,c+1) && !isDot(r,c+1))) { g[r][c] = 'J'; fnd = true; }
			}
		}
		if(!fnd) break;
	}

	ull answer1 = calcScore();
	cout << "PART1 answer = " << answer1 << endl;
}

void part2()
{
	//cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	//readInput("test_input1.txt");
	//part1();
	//print();
	//check1();

	//readInput("test_input2.txt");
	//part1();
	//print();
	//check2();

	readInput("input.txt");
	part1();
	//print();

	return 0;
}
