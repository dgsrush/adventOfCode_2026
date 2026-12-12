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

vector<string> data;

void readInput(const string &fileName)
{
	data.clear();
	ReadFile inf(fileName);
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		data.push_back(ss);
	}
	inf.close();
}

long long toInt(const string &ss, long long acc)
{
	if(ss == "acc") return acc;
	return std::stoll(ss);
}

bool doCompare(const string &cp, long long acc, long long vl)
{
	if(cp == "<" && acc < vl) return true;
	if(cp == ">" && acc > vl) return true;
	return false;
}

long long doCalc(const string &op, long long ils, long long irs)
{
	if(op == "-") return (ils - irs);
	return (ils + irs);
}

void part1()
{
	long long acc = 2026;
	for(string ss : data)
	{
		vector<string> ops;
		Utils::tokenize(ss, " ", ops);
		long long ils = toInt(ops[2], acc);
		long long irs = toInt(ops[4], acc);
		if(ops.size() == 5)
			acc = doCalc(ops[3], ils, irs);
		else if(ops.size() == 9)
		{
			long long ivl = std::stoll(ops[8]);
			if(doCompare(ops[7], acc, ivl))
				acc = doCalc(ops[3], ils, irs);
		}
	}
	cout << "PART1 answer = " << acc << endl;
}

void part2()
{
	//cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	//readInput("test_input.txt");
	//part1();
	readInput("input.txt");
	part1();
	return 0;
}
