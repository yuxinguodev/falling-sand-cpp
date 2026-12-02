#include "Test.h"
#include <iostream>


int countCharacter(const char grid[HEIGHT][WIDTH], char target)
{
	int count = 0;

	for (int i = 0; i < HEIGHT; i++)
	{
		for (int j = 0; j < WIDTH; j++)
		{
			if (grid[i][j] == target)
			{
				count++;
			}
		}
	}

	return count;
}