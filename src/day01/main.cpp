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
#include"ReadFile.h"
#include"Utils.h"

using std::cout;
using std::endl;
using std::map;
using std::queue;
using std::set;
using std::string;
using std::vector;

std::vector<uint32_t> data;

class Row
{
public:
	Row(uint32_t i1, uint32_t i2) : id(i1), cnt(i2) {}
	uint32_t id, cnt;
	void print() { cout << id << " " << cnt << endl; }
};

/////

void readInput(const std::string &fileName)
{
	data.clear();
	ReadFile inf(fileName);
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		uint32_t id = std::stoul(ss);
		data.push_back(id);
	}
	inf.close();
}

void part1and2()
{
	std::map<uint32_t, uint32_t> cnts;
	for(uint32_t &id : data)
	{
		if(cnts.count(id) == 0)
			cnts[id] = 1;
		else
			cnts[id] = cnts[id] + 1;
	}

	vector<Row> rows;
	for(const auto & [id, cnt] : cnts)
		rows.emplace_back(id, cnt);

	std::sort(rows.begin(), rows.end(), [](Row a, Row b)
	{
		return a.cnt > b.cnt;
	});

	//for(Row &row : rows)
	//	row.print();

	uint32_t answer1 = rows[0].id * rows[1].id * rows[2].id;
	int len = rows.size();
	uint32_t answer2 = rows[len-3].id * rows[len-2].id * rows[len-1].id;

	cout << "PART1 answer = " << answer1 << endl;
	cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	//readInput("test_input.txt");
	readInput("input.txt");
	part1and2();
	return 0;
}
