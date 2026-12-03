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

vector<string> grid;
uint32_t w = 0;
uint32_t h = 0;

void readInput(const string &fileName)
{
	ReadFile inf(fileName);
	string ss;
	while(inf.readLine(ss))
	{
		if(ss.empty()) continue;
		grid.push_back(ss);
	}
	inf.close();
	w = grid[0].length();
	h = grid.size();
}

bool isTree(uint32_t y, uint32_t x)
{
	if(x < 0 || x >= w) return false;
	if(y < 0 || y >= h) return false;
	if(grid[y][x] == '#') return true;
	return false;
}

uint32_t getCount(uint32_t y, uint32_t x)
{
	uint32_t cnt = 0;
	uint32_t i = 1;
	while(true)
	{
		if((x + i) == w || (y + i) == h) break;
		if(isTree(y, x+i) && isTree(y+i, x) && isTree(y+i, x+i))
			cnt++;
		i++;
	}
	return cnt;
}

void part1()
{
	int answer1 = 0;
	for(uint32_t y = 0; y < (h-1); y++)
	{
		for(uint32_t x = 0; x < (w-1); x++)
		{
			if(isTree(y, x))
				answer1 += getCount(y, x);
		}
	}
	cout << "PART1 answer = " << answer1 << endl;
}

bool isRotatedSquare(uint32_t y, uint32_t x, uint32_t sy, uint32_t sx)
{
	uint32_t y1 = y;
	uint32_t x1 = x;
	uint32_t y2 = y + sy;
	uint32_t x2 = x + sx;
	uint32_t y3 = y2 + sx;
	uint32_t x3 = x2 - sy;
	uint32_t y4 = y + sx;
	uint32_t x4 = x - sy;
	if(isTree(y1, x1) && isTree(y2, x2) && isTree(y3, x3) && isTree(y4, x4))
		return true;
	return false;
}

void part2()
{
	int answer2 = 0;
	for(uint32_t y = 0; y < (h-1); y++)
	{
		for(uint32_t x = 0; x < (w-1); x++)
		{
			if(isTree(y, x))
			{
				answer2 += getCount(y, x);
				for(uint32_t yy = (y+1); yy < h; yy++)
				{
					for(uint32_t xx = (x+1); xx < w; xx++)
					{
						if(isTree(yy, xx))
						{
							uint32_t sx = xx - x;
							uint32_t sy = yy - y;
							if(isRotatedSquare(y, x, sy, sx))
								answer2++;
						}
					}
				}
			}
		}
	}
	cout << "PART2 answer = " << answer2 << endl;
}

int main()
{
	//readInput("test_input.txt");
	readInput("input.txt");
	part1();
	part2();
	return 0;
}
