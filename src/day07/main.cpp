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

class Row;
map<string, Row> rows;

class Row
{
public:
	Row(string nam, string txt);
	void print();
	void getNeed(set<string> &);
	bool solve();

	string name, text;
	int row = 0, col = 0;
	bool solved = false;
};

Row::Row(string nam, string txt) : name(nam), text(txt)
{
	vector<string> tkns;
	Utils::tokenize(text, " ,", tkns);
	if(tkns.size() > 4 && tkns[1] == "is" && tkns[2] == "at")
	{
		row = std::stoi(tkns[3]);
		col = std::stoi(tkns[4]);
		solved = true;
	}
}

void Row::print()
{
	if(solved)
		cout << name << " row=" << row << " col=" << col << endl;
	else
		cout << name << "\ttext=" << text << endl;
}

void Row::getNeed(set<string> &ret)
{
	if(solved) return;
	vector<string> tkns;
	Utils::tokenize(text, " ,", tkns);
	if(tkns[2] == "between")
	{
		ret.insert(tkns[3]);
		ret.insert(tkns[5]);
	}
	else if(tkns[4] == "from")
		ret.insert(tkns[5]);
}

bool Row::solve()
{
	vector<string> tkns;
	Utils::tokenize(text, " ,", tkns);
	if(tkns[2] == "between")
	{
		string need1 = tkns[3];
		string need2 = tkns[5];
		if(rows.count(need1) == 1 && rows.count(need2) == 1)
		{
			const Row &nd1 = rows.at(need1);
			const Row &nd2 = rows.at(need2);
			if(nd1.solved && nd2.solved)
			{
				row = (nd1.row + nd2.row) / 2;
				col = (nd1.col + nd2.col) / 2;
				solved = true;
			}
		}
	}
	else if(tkns[4] == "from")
	{
		if(rows.count(tkns[5]) == 1)
		{
			const Row &nd = rows.at(tkns[5]);
			if(nd.solved)
			{
				row = nd.row + std::stoi(tkns[2]);
				col = nd.col + std::stoi(tkns[3]);
				solved = true;
			}
		}
	}
	return solved;
}

//////////////////////////////////////////////////

void readInput(const string &fileName)
{
	rows.clear();
	ReadFile inf(fileName);
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;

		vector<string> tkns;
		Utils::tokenize(ss, " ", tkns);

		string name = tkns[0];
		rows.emplace(name, Row(name, ss));
	}
	inf.close();
}

void part1(const string &find)
{
	set<string> todo;
	rows.at(find).getNeed(todo);
	todo.insert(find);

	while(!todo.empty())
	{
		set<string> dels;
		set<string> adds;
		for(string name : todo)
		{
			Row &r = rows.at(name);
			if(!r.solved)
			{
				if(r.solve())
					dels.insert(name);
				else
				{
					set<string> needs;
					r.getNeed(needs);
					for(const string &n : needs)
					{
						if(!rows.at(n).solved)
							adds.insert(n);
					}
				}
			}
			else
				dels.insert(name);
		}
		for(string a : adds)
			todo.insert(a);
		for(string d : dels)
			todo.erase(d);
	}

	cout << "PART1 answer = ";
	rows.at(find).print();

	//for(auto itr = rows.begin(); itr != rows.end(); itr++)
	//	itr->second.print();
}

int main()
{
	readInput("test_input.txt");
	part1("SHOVEL");
	readInput("input.txt");
	part1("SHOVEL");
	return 0;
}
