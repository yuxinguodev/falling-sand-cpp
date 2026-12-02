#include <iostream>
#include <Windows.h>

#include "Test.h"
#include "ConsoleUtils.h"
#include "Random.h"



char map[HEIGHT][WIDTH];


void printFrame(const char grid[HEIGHT][WIDTH])
{
	gotoXY(0, 0);

	for (int y = 0; y < HEIGHT; y++)
	{
		for (int x = 0; x < WIDTH; x++)
		{
			std::cout << grid[y][x];
		}
		std::cout << '\n';
	}
	std::cout << '\n';
}


void fillGrid(char grid[HEIGHT][WIDTH], char value)
{
	for (int y = 0; y < HEIGHT; y++)
	{
		for (int x = 0; x < WIDTH; x++)
		{
			grid[y][x] = value;
		}
	}
}


bool isInBounds(int x, int y)
{
	if (x < 0 || x >= WIDTH)
	{
		return false;
	}
	if (y < 0 || y >= HEIGHT)
	{
		return false;
	}
	return true;
}


bool isEmpty(const char grid[HEIGHT][WIDTH], int x, int y)
{
	return grid[y][x] == EMPTY;
}


bool canMove(const char grid[HEIGHT][WIDTH], int newX, int newY)
{
	return isInBounds(newX, newY) && isEmpty(grid, newX, newY);
}


void move(char grid[HEIGHT][WIDTH], int oldX, int oldY, int newX, int newY)
{
	grid[newY][newX] = grid[oldY][oldX];
	grid[oldY][oldX] = EMPTY;
}

bool tryMove(char grid[HEIGHT][WIDTH], int oldX, int oldY, int newX, int newY)
{
	if (canMove(grid, newX, newY)) 
	{
		move(grid, oldX, oldY, newX, newY); 
		return true;
	}
	return false;
}



int main()
{
    clearScreen(); 
		
	fillGrid(map, EMPTY);

	map[0][10] = SAND;

	bool moved = true;

	while (moved)
	{
		moved = false;
		//scan
		for (int y = HEIGHT - 1; y >= 0; y--)
		{
			for (int x = 0; x < WIDTH; x++)
			{
				//如果有Sand
				if (map[y][x] == SAND)
				{
					//如果能够移动 -> moved = true
					if (tryMove(map, x, y, x, y + 1))
					{
						moved = true;
					}
				}
				
			}
		}

		printFrame(map);
		Sleep(500);

	}
}

//class particle
//{
//private:
//	std::string name;
//	float density;
//	float velocity;
//	int color; //RGB
//
//public:
//	particle();
//
//	std::string SetName();
//	float SetDensity;
//	float SetVelocity();
//	int SetColor();
//	void MovementLogic();
//
//
//};

 /*std::cout << "Sand count: " << countCharacter(map, SAND)
		<< " (expect " << MAX_SAND << ")\n";*/