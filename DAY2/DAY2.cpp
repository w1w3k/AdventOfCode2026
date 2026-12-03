#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main()
{
	int dist = 0;

	char colors[6] = { 'r', 'o', 'y', 'g', 'b', 'v' };

	int steps[6] = { 6, 1, 2, 3, 4, 5 };

	string moveSequence;

	ifstream MyReadFile("Input.txt");

	getline(MyReadFile, moveSequence);

	int nr_of_colors = moveSequence.size();

	char next_color;
	
	// we see in which position in the pattern the next letter is so we can add the steps the robot would make
	
	for (int i = 0; i < nr_of_colors; i++)
	{
		next_color = moveSequence[i];

		int j = 0;

		while (colors[j] != next_color)
		{
			j += 1;
		}

		if (steps[j] == 0 || steps[j] == 6) // if its the same letter no need to change the table
		{
			dist += 6;
		}
		else
		{
			int move = steps[j];

			dist += move;

			for (int n = 0; n < 6; n++)
			{
				steps[n] = (steps[n] - move + 6) % 6; // we change each number in steps table to correspond on which color the robot stands now
			}
		}
	}

	int best_dist = 0;

	int counts[256] = {};

	for (unsigned char c : moveSequence)
	{
		counts[c]++;
	}

	int skipped_steps_from_the_back = 0;

	// we need to count how many letters from the back are missing in the input so we can add them later

	for (char c : {'o', 'y', 'g', 'b', 'v'})
	{
		if (counts[c] == 0)
		{
			skipped_steps_from_the_back += 1;
		}
		else
		{
			break;
		}
	}

	int r_count = counts['r'];
	int o_count = counts['o'];
	int y_count = counts['y'];
	int g_count = counts['g'];
	int b_count = counts['b'];
	int v_count = counts['v'];

	int i = 0;
	
	// basically we start from the r so we can just multiply the number of r's in the input by 6 and then we go from the back of the
	// steps table. if lest say v is missing then the sequence of 5 + (v_count - 1) * 6 = -1 which changes the number of steps in front of b
	// to 4 because we are skipping v and the same for every other letter. we need to add skipped_steps_from_the_back at the end so if we
	// change the sequences to -1 after the program should stop running we can add it back so it can be neutral
	
	best_dist = r_count * 6 + 5 + (v_count - 1) * 6 + 5 + (b_count - 1) * 6 + 5 + (g_count - 1) * 6 + 5 + (y_count - 1) * 6 + 5 + (o_count - 1) * 6 + skipped_steps_from_the_back;

	cout << dist << endl << best_dist << endl;

	MyReadFile.close();

	return 0;
}