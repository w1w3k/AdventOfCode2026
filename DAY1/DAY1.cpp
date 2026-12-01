#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <algorithm>
#include <vector>


using namespace std;

int main() 
{

	string myText;
	
	ifstream MyReadFile("Input.txt");

	map<int, int> Nr_of_Id;

	// reads the input and makes a map of values + how often do they appear

	while (getline(MyReadFile, myText)) {

		int Idx = stoi(myText);

		Nr_of_Id[Idx]++;
	}

	// we copy the map to vector so we can use sort based on the second value (nr of instances) ascending
	
	vector<pair<int, int>> Sorted(Nr_of_Id.begin(), Nr_of_Id.end());

	sort(Sorted.begin(), Sorted.end(), [](auto& left, auto& right) {
		return left.second < right.second;});

	int max_lines = Sorted.size();

	int lines = 1;

	int output_highest = 1;

	int output_lowest = 1;

	// we need 3 highest / lowest numbers so we get them from the sorted list based on 3 first and 3 last entries
	
	for (auto Nr : Sorted)
	{
		if (lines < 4) 
		{
			output_lowest *= Nr.first;
		}
		
		else if (max_lines - lines < 3)
		{
			output_highest *= Nr.first;
		}
		lines += 1;
	}

	cout << "3 biggest id numbers multiplied: " << output_highest << endl;

	cout << "3 lowest id numbers multiplied: " << output_lowest << endl;

	MyReadFile.close();

	return 0;
}