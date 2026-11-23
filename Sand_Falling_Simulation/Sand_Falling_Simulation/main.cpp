#include <iostream>
#include "ConsoleUtils.h"
#include <Windows.h>

constexpr char EMPTY = '0';
constexpr char SAND = '*';
constexpr char WATER = '~';

constexpr int WIDTH = 20;
constexpr int HEIGHT = 20;

char map[HEIGHT][WIDTH];


void printFrame()
{
	gotoXY(0, 0);

	for (int y = 0; y < HEIGHT; y++)
	{
		for (int x = 0; x < WIDTH; x++)
		{
			std::cout << map[y][x];
		}
		std::cout << '\n';
	}
	std::cout << '\n';
}

int main()
{

	clearScreen();   // 只在开始时清一次


	//initialize an empty screen
	for (int y = 0; y < HEIGHT; y++)
	{
		for (int x = 0; x < WIDTH; x++)
		{
			map[y][x] = EMPTY;
		}
	}

	//create a sand
	map[0][10] = SAND;
	map[0][3] = WATER;
	map[0][16] = SAND;
	//print this frame
	printFrame();

	//when sand reach to the screen bottom
	bool moved = true;
	while (moved)
	{
		moved = false;
		//scan the whole map from the bottom
		for (int y = HEIGHT - 2; y >= 0; y--)
		{
			for (int x = 0; x < WIDTH; x++)
			{
				//update next frame
				if (map[y][x] == SAND && map[y + 1][x] == EMPTY)
				{
					map[y][x] = EMPTY;
					map[y + 1][x] = SAND;

					moved = true;
				}
			}
		}

		//print this frame
		printFrame();
		Sleep(100);
	}



}
