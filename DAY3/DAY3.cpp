#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

bool isTree(const vector<string>& TreeMap, int r, int c)
{
	int rows = TreeMap.size();
	int cols = TreeMap[0].size();
	return (r >= 0 && r < rows && c >= 0 && c < cols && TreeMap[r][c] == '#');
}

int main()
{
	string Treeline;
	ifstream TREES("Input.txt");

	vector<string> TreeMap;

	while (getline(TREES, Treeline))
	{
		TreeMap.push_back(Treeline);
	}

	TREES.close();

	vector<pair<int, int>> trees;

	for (int r = 0; r < TreeMap.size(); r++)
	{
		for (int c = 0; c < TreeMap[r].size(); c++)
		{
			if (TreeMap[r][c] == '#')
			{
				trees.push_back({ r, c });
			}
		}
	}

	int squares = 0;

	for (int i = 0; i < trees.size(); i++)
	{
		for (int j = 0; j < trees.size(); j++)
		{
			if (i == j) continue;

			int r1 = trees[i].first;
			int c1 = trees[i].second;
			int r2 = trees[j].first;
			int c2 = trees[j].second;

			int dr = r2 - r1;
			int dc = c2 - c1;

			int r3 = r2 - dc;
			int c3 = c2 + dr;

			int r4 = r1 - dc;
			int c4 = c1 + dr;

			if (isTree(TreeMap, r3, c3) && isTree(TreeMap, r4, c4))
			{
				squares++;
			}
		}
	}

	cout << squares / 4 << endl;

	return 0;
}