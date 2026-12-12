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
#include"PngWrite.h"

using std::cout;
using std::endl;
using std::map;
using std::queue;
using std::set;
using std::string;
using std::vector;

//////////////////////////////////////////////////

class Grid
{
public:
	Grid() : wh(0) {}
	~Grid() { clear(); }
	void addRow(const string &);
	char get(int r, int c);
	void print();
	void replace(Grid &);
	void clear();

	int wh;
	vector<string> dd;
};

void Grid::clear()
{
	wh = 0;
	dd.clear();
}

void Grid::addRow(const string &ss)
{
	if(wh == 0) wh = ss.length();
	dd.push_back(ss);
}

char Grid::get(int r, int c)
{
	if(wh == 0) return ' ';
	return dd[r][c];
}

void Grid::print()
{
	for(const string &s : dd)
		cout << s << endl;
	cout << endl;
}

void Grid::replace(Grid &rep)
{
	wh = rep.wh;
	dd.clear();
	for(const string &s : rep.dd)
		dd.push_back(s);
}

/////

class Grids
{
public:
	Grids(char nam) : name(nam) {}
	void print();
	void replace();
	void clearNew();

	char name;
	Grid recursive;
	Grid mundane;
	Grid newRec;
	Grid newMun;
};

void Grids::replace()
{
	recursive.replace(newRec);
	mundane.replace(newMun);
	clearNew();
}

void Grids::clearNew()
{
	newRec.clear();
	newMun.clear();
}

void Grids::print()
{
	cout << "Name: " << name << endl;
	recursive.print();
	cout << endl;
	mundane.print();
	cout << endl;
}

vector<char> all;
map<char,Grids *> data;

//////////////////////////////////////////////////

void readInput(const string &fileName)
{
	ReadFile inf(fileName);
	string ss;
	char name = ' ';
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		if(ss.substr(0,4) == "Room")
		{
			name = ss.substr(6,1)[0];
			all.push_back(name);
			Grids *gs = new Grids(name);
			data[name] = gs;
			inf.readLine(ss);
			while(true)
			{
				inf.readLine(ss);
				if(ss.empty()) break;
				gs->recursive.addRow(ss);
			}
			while(true)
			{
				inf.readLine(ss);
				if(ss.empty()) break;
				gs->mundane.addRow(ss);
			}
		}
	}
	inf.close();
}

void expand(Grids *gs)
{
	int wh = gs->recursive.wh;
	for(int r = 0; r < wh; r++)
	{
		for(int rr = 0; rr < wh; rr++)
		{
			string adm = "", adr = "";
			for(int c = 0; c < wh; c++)
			{
				char ch = gs->recursive.get(r,c);
				adm += data[ch]->mundane.dd[rr];
				adr += data[ch]->recursive.dd[rr];
			}
			gs->newMun.addRow(adm);
			gs->newRec.addRow(adr);
		}
	}
}

void cleanup()
{
	for(char name : all)
		delete data[name];
	data.clear();
	all.clear();
}

void part1()
{
	data['T']->mundane.print();

	for(int i = 0; i < 2; i++) //if we go past 2, we run out of memory
	{
		for(char ch : all)
			expand(data[ch]);
		for(char ch : all)
			data[ch]->replace();
		data['T']->mundane.print();
	}

	//cout << "PART1 answer = " << answer1 << endl;

	cleanup();
}

void part2()
{
	//cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	readInput("test_input.txt");
	part1();
	//readInput("input.txt");
	//part1();
	return 0;
}
