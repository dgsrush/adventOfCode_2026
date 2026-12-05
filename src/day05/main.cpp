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

vector<string> ll;

void readInput(const string &fileName)
{
	ReadFile inf(fileName);
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		Utils::tokenize(ss, " []", ll);
	}
	inf.close();
}

int char2int(char c)
{
	char buf[2] = { c, 0 };
	return std::stoi(buf);
}

int replace(int val, char c1, char c2)
{
	string fr = Utils::toString(c1);
	string to = Utils::toString(c2);
	string ss = std::to_string(val);
	Utils::replaceAll(ss, fr, to);
	return std::stoi(ss);
}

int backsp(int val)
{
	string ss = std::to_string(val);
	if(ss.size() == 1) return 0;
	ss.pop_back();
	return std::stoi(ss);
}

int octal(int val)
{
	std::string ss = std::format("{:o}", val);
	return std::stoi(ss);
}

int append(int val, string s)
{
	string ss = std::to_string(val);
	ss += s;
	return std::stoi(ss);
}

void getPermutationsWithRepetition(const string &characters, string &current, int length, vector<string> &results)
{
	if(current.length() == length)
	{
		results.push_back(current);
		return;
	}
	for(char c : characters)
	{
		current.push_back(c);
		getPermutationsWithRepetition(characters, current, length, results);
		current.pop_back();
	}
}

vector<string> generateAllPermutations(const string &characters, int length)
{
	vector<string> results;
	string current = "";
	if(length <= 0 || characters.empty())
		return results;
	getPermutationsWithRepetition(characters, current, length, results);
	return results;
}

int process(int val, string s)
{
	if(s[0] == '*')
		val *= char2int(s[1]);
	else if(s[0] == '/')
		val /= char2int(s[1]);
	else if(s.length() == 4 && s[1] == '-' && s[2] == '>')
		val = replace(val, s[0], s[3]);
	else if(s == "oct")
		val = octal(val);
	else if(s == "bksp")
		val = backsp(val);
	else
		val = append(val, s);
	return val;
}

void part1()
{
	set<int> values;
	for(const string &s : ll)
	{
		int val = process(0, s);
		values.insert(val);
	}

	string ps = "0123456789";
	ps = ps.substr(0, (int)ll.size());

	vector<string> perms = generateAllPermutations(ps, 2);
	for(const std::string &perm : perms)
	{
		int val = 0;
		val = process(val, ll[char2int(perm[0])]);
		val = process(val, ll[char2int(perm[1])]);
		values.insert(val);
	}

	perms = generateAllPermutations(ps, 3);
	for(const std::string &perm : perms)
	{
		int val = 0;
		val = process(val, ll[char2int(perm[0])]);
		val = process(val, ll[char2int(perm[1])]);
		val = process(val, ll[char2int(perm[2])]);
		values.insert(val);
	}

	int answer1 = 0;
	for(int val : values)
		answer1 += val;

	cout << "PART1 answer = " << answer1 << endl;
}

void part2()
{
	int answer2 = 0;

	vector<int> todo;
	set<int> done;
	todo.push_back(0);
	done.insert(0);

	while(todo.size() > 0)
	{
		int val = todo.back();
		answer2 += val;
		todo.pop_back();

		for(int i = 0; i < ll.size(); i++)
		{
			int vv = process(val, ll[i]);
			if(vv < 10000 && !done.count(vv))
			{
				todo.push_back(vv);
				done.insert(vv);
			}
		}
	}

	cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	readInput("test_input.txt");
	part1();
	part2();
	readInput("input.txt");
	part1();
	part2();
	return 0;
}
