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

/////

string data;
map<string,int> dist;

void readInput(const string &fileName)
{
	ReadFile inf(fileName);
	inf.readLine(data);
	inf.close();

	dist["rr"] = 6; dist["ro"] = 1; dist["ry"] = 2; dist["rg"] = 3; dist["rb"] = 4; dist["rv"] = 5;
	dist["or"] = 5; dist["oo"] = 6; dist["oy"] = 1; dist["og"] = 2; dist["ob"] = 3; dist["ov"] = 4;
	dist["yr"] = 4; dist["yo"] = 5; dist["yy"] = 6; dist["yg"] = 1; dist["yb"] = 2; dist["yv"] = 3;
	dist["gr"] = 3; dist["go"] = 4; dist["gy"] = 5; dist["gg"] = 6; dist["gb"] = 1; dist["gv"] = 2;
	dist["br"] = 2; dist["bo"] = 3; dist["by"] = 4; dist["bg"] = 5; dist["bb"] = 6; dist["bv"] = 1;
	dist["vr"] = 1; dist["vo"] = 2; dist["vy"] = 3; dist["vg"] = 4; dist["vb"] = 5; dist["vv"] = 6;
}

uint32_t part1(string ss)
{
	string pre = "r";
	uint32_t d = 0;
	for(int i = 0; i < ss.length(); i++)
	{
		string cur = ss.substr(i, 1);
		d += dist[pre + cur];
		pre = cur;
	}
	return d;
}

void part2()
{
	int cntr = 0; int cnto = 0; int cnty = 0;
	int cntg = 0; int cntb = 0; int cntv = 0;
	for(int i = 0; i < data.length(); i++)
	{
		if     (data[i] == 'r') cntr++;
		else if(data[i] == 'o') cnto++;
		else if(data[i] == 'y') cnty++;
		else if(data[i] == 'g') cntg++;
		else if(data[i] == 'b') cntb++;
		else if(data[i] == 'v') cntv++;
	}
	string out = "";
	string pre = "r";
	while(true)
	{
		if(pre == "r")
		{
			if     (cntr > 0) { for(int i = 0; i < cntr; i++) out += "r"; cntr = 0; pre = "r"; }
			else if(cntv > 0) { for(int i = 0; i < cntv; i++) out += "v"; cntv = 0; pre = "v"; }
			else if(cntb > 0) { for(int i = 0; i < cntb; i++) out += "b"; cntb = 0; pre = "b"; }
			else if(cntg > 0) { for(int i = 0; i < cntg; i++) out += "g"; cntg = 0; pre = "g"; }
			else if(cnty > 0) { for(int i = 0; i < cnty; i++) out += "y"; cnty = 0; pre = "y"; }
			else if(cnto > 0) { for(int i = 0; i < cnto; i++) out += "o"; cnto = 0; pre = "o"; }
		}
		else if(pre == "o")
		{
			if     (cnto > 0) { for(int i = 0; i < cnto; i++) out += "o"; cnto = 0; pre = "o"; }
			else if(cntr > 0) { for(int i = 0; i < cntr; i++) out += "r"; cntr = 0; pre = "r"; }
			else if(cntv > 0) { for(int i = 0; i < cntv; i++) out += "v"; cntv = 0; pre = "v"; }
			else if(cntb > 0) { for(int i = 0; i < cntb; i++) out += "b"; cntb = 0; pre = "b"; }
			else if(cntg > 0) { for(int i = 0; i < cntg; i++) out += "g"; cntg = 0; pre = "g"; }
			else if(cnty > 0) { for(int i = 0; i < cnty; i++) out += "y"; cnty = 0; pre = "y"; }
		}
		else if(pre == "y")
		{
			if     (cnty > 0) { for(int i = 0; i < cnty; i++) out += "y"; cnty = 0; pre = "y"; }
			else if(cnto > 0) { for(int i = 0; i < cnto; i++) out += "o"; cnto = 0; pre = "o"; }
			else if(cntr > 0) { for(int i = 0; i < cntr; i++) out += "r"; cntr = 0; pre = "r"; }
			else if(cntv > 0) { for(int i = 0; i < cntv; i++) out += "v"; cntv = 0; pre = "v"; }
			else if(cntb > 0) { for(int i = 0; i < cntb; i++) out += "b"; cntb = 0; pre = "b"; }
			else if(cntg > 0) { for(int i = 0; i < cntg; i++) out += "g"; cntg = 0; pre = "g"; }
		}
		else if(pre == "g")
		{
			if     (cntg > 0) { for(int i = 0; i < cntg; i++) out += "g"; cntg = 0; pre = "g"; }
			else if(cnty > 0) { for(int i = 0; i < cnty; i++) out += "y"; cnty = 0; pre = "y"; }
			else if(cnto > 0) { for(int i = 0; i < cnto; i++) out += "o"; cnto = 0; pre = "o"; }
			else if(cntr > 0) { for(int i = 0; i < cntr; i++) out += "r"; cntr = 0; pre = "r"; }
			else if(cntv > 0) { for(int i = 0; i < cntv; i++) out += "v"; cntv = 0; pre = "v"; }
			else if(cntb > 0) { for(int i = 0; i < cntb; i++) out += "b"; cntb = 0; pre = "b"; }
		}
		else if(pre == "b")
		{
			if     (cntb > 0) { for(int i = 0; i < cntb; i++) out += "b"; cntb = 0; pre = "b"; }
			else if(cntg > 0) { for(int i = 0; i < cntg; i++) out += "g"; cntg = 0; pre = "g"; }
			else if(cnty > 0) { for(int i = 0; i < cnty; i++) out += "y"; cnty = 0; pre = "y"; }
			else if(cnto > 0) { for(int i = 0; i < cnto; i++) out += "o"; cnto = 0; pre = "o"; }
			else if(cntr > 0) { for(int i = 0; i < cntr; i++) out += "r"; cntr = 0; pre = "r"; }
			else if(cntv > 0) { for(int i = 0; i < cntv; i++) out += "v"; cntv = 0; pre = "v"; }
		}
		else if(pre == "v")
		{
			if     (cntv > 0) { for(int i = 0; i < cntv; i++) out += "v"; cntv = 0; pre = "v"; }
			else if(cntb > 0) { for(int i = 0; i < cntb; i++) out += "b"; cntb = 0; pre = "b"; }
			else if(cntg > 0) { for(int i = 0; i < cntg; i++) out += "g"; cntg = 0; pre = "g"; }
			else if(cnty > 0) { for(int i = 0; i < cnty; i++) out += "y"; cnty = 0; pre = "y"; }
			else if(cnto > 0) { for(int i = 0; i < cnto; i++) out += "o"; cnto = 0; pre = "o"; }
			else if(cntr > 0) { for(int i = 0; i < cntr; i++) out += "r"; cntr = 0; pre = "r"; }
		}

		if(cntr == 0 && cnto == 0 && cnty == 0 && cntg == 0 && cntb == 0 && cntv == 0)
			break;
	}

	uint32_t answer2 = part1(out);
	cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	//readInput("test_input.txt");
	readInput("input.txt");
	uint32_t p1 = part1(data);
	cout << "PART1 answer = " << p1 << endl;
	part2();
	return 0;
}
