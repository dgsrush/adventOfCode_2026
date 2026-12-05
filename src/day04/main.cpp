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
#include"ReadFile.h"
#include"Utils.h"

using std::cout;
using std::endl;
using std::map;
using std::queue;
using std::set;
using std::string;
using std::vector;

vector<string> data;

void readInput1(const string &fileName)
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

void readInput2(const string &fileName)
{
	data.clear();
	string out = "";
	ReadFile inf(fileName);
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		out += ss;
	}
	data.push_back(out);
	inf.close();
}

std::string getCharsInString(const std::string &ss)
{
	set<char> chars;
	for(char c : ss)
		chars.insert(c);
	string ret = "";
	for(char c : chars)
		if(c != '?') ret.append(1, c);
	return ret;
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

void part1()
{
	int answer1 = 0;
	for(const std::string ss : data)
	{
		string regx = ss;
		Utils::replaceAll(regx, "?", ".");
		std::regex re(regx);

		string chars = getCharsInString(ss);
		if(chars.empty()) chars = "b";

		int curlen = chars.size();
		while(true)
		{
			bool fnd = false;
			vector<string> perms = generateAllPermutations(chars, curlen);
			for(const string &perm : perms)
			{
				string test = perm;
				while(test.length() < ss.length())
					test += perm;
				test = test.substr(0, ss.length());

				if(std::regex_match(test, re))
				{
					fnd = true;
					answer1 += curlen;
					break;
				}
			}

			if(fnd) break;
			curlen++;
		}
	}
	cout << "PART1 answer = " << answer1 << endl;
}

bool allGood(const string &ss, int size, int offset, int cnt)
{
	set<char> chars;
	for(int i = offset; i < cnt; i += size)
		chars.insert(ss[i]);
	if(chars.size() == 1 || (chars.size() == 2 && chars.count('?') == 1)) return true;
	return false;
}

void part2()
{
	string ss = data[0];
	int cnt = ss.length();
	int size = 1;
	while(true)
	{
		bool fnd = true;
		for(int offset = 0; offset < size; offset++)
		{
			if(!allGood(ss, size, offset, cnt))
			{
				fnd = false;
				break;
			}
		}
		if(fnd) break;
		size++;
	}
	cout << "PART2 answer = " << size << endl;
}

int main()
{
	readInput1("test_input1.txt");
	part1();
	readInput1("input.txt");
	part1();
	readInput2("test_input2.txt");
	part2();
	readInput2("input.txt");
	part2();
	return 0;
}
