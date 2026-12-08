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

string ss = "";
int pw_start = 0;
int pw_len = 0;

void readInput(const string &fileName)
{
	ss = "";
	pw_start = 0;
	pw_len = 0;

	ReadFile inf(fileName);
	string s;
	while(inf.readLine(s))
	{
		if(s.empty()) continue;
		vector<string> ll;
		Utils::tokenize(s, " :", ll);
		if(ss.empty())
			ss = ll[1];
		else if(pw_start == 0)
			pw_start = std::stoi(ll[2]) - 1;
		else
			pw_len = std::stoi(ll[2]);
	}
	inf.close();
}

string rev(string s, int curpos, int curlen)
{
	string r = s.substr(curpos, curlen);
	std::reverse(r.begin(), r.end());
	return r;
}

void part1()
{
	int target_len = pw_start + pw_len;
	int curpos = 0;
	int curlen = 1;

	int len = ss.length();
	while(len < target_len)
	{
		string r = rev(ss, curpos, curlen);
		ss += r;
		curpos++;
		curlen++;
		len += r.length();

	}

	string answer1 = ss.substr(pw_start, pw_len);
	cout << "PART1 answer = " << answer1 << endl;
}

void part2() {}

int main()
{
	readInput("test_input.txt");
	part1();
	readInput("input.txt");
	part1();
	return 0;
}
