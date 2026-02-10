#include "Game.hpp"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <random>

Game::Game() 
	:isRunning(true)
	,selectCell(-1, -1)
{
	srand(time(NULL));
	setlocale(LC_ALL, "ru_RU.UTF-8");

	win.create(sf::VideoMode(WIN_SIZE, WIN_SIZE), "Sudoku", sf::Style::Titlebar | sf::Style::Close);

	font.loadFromFile("arial.ttf");

	hp = 5;

	drawlines();
	drawboard();
}

bool Game::solveSudoku(int row, int col)
{
	if (row == CELL_NUM)
	{
		return true;
	}

	int newRow = row;
	int newCol = col + 1;
	if (newCol == CELL_NUM)
	{
		newRow++;
		newCol = 0;
	}

	if (board[row][col] != 0)
	{
		return solveSudoku(newRow, newCol);
	}

	std::vector<int> number = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
	std::shuffle(number.begin(), number.end(), std::default_random_engine());

	for (int num : number)
	{
		if (myCheck(num, row, col))
		{
			board[row][col] = num;

			if (solveSudoku(newRow, newCol))
			{
				return true;
			}

			board[row][col] = 0;
		}
	}

	return false;
}

void Game::drawboard()
{
	for (int row = 0; row < CELL_NUM; row++)
	{
		for (int col = 0; col < CELL_NUM; col++)
		{
			board[row][col] = 0;
		}
	}

	solveSudoku(0, 0);
	cope_board = board;

	for (int row = 0; row < CELL_NUM; row++)
	{
		for (int col = 0; col < CELL_NUM; col++)
		{
			board[row][col] = 0;
		}
	}

	int rndNum = rand() % 11 + 100;

	for (int i = 0; i < rndNum; i++)
	{
		int rndRow = rand() % 9;
		int rndCol = rand() % 9;
		board[rndRow][rndCol] = cope_board[rndRow][rndCol];
	}
}

bool Game::myCheck(int number, int row, int col)
{
	for (int i = 0; i < CELL_NUM; i++)
	{
		if (board[i][col] == number)
		{
			return false;
		}
	}

	for (int i = 0; i < CELL_NUM; i++)
	{
		if (board[row][i] == number)
		{
			return false;
		}
	}

	int bigRow = (row / 3) * 3;
	int bigCol = (col / 3) * 3;

	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			int checkRow = bigRow + i;
			int checkCol = bigCol + j;

			if (checkRow == row && checkCol == col)
			{
				continue;
			}

			if (board[checkRow][checkCol] == number)
			{
				return false;
			}
		}
	}

	return true;
}

void Game::drawnumber()
{
	for (int row = 0; row < CELL_NUM; row++)
	{
		for (int col = 0; col < CELL_NUM; col++)
		{
			int number = board[row][col];

			if (number != 0)
			{
				sf::Text text;
				text.setFont(font);
				text.setString(std::to_string(number));
				text.setCharacterSize(60);
				text.setFillColor(sf::Color::Black);

				sf::FloatRect textBount(text.getLocalBounds());
				text.setOrigin(textBount.left + textBount.width / 2.0f, textBount.top + textBount.height / 2.0f);

				float posX = col * CELL_SIZE + CELL_SIZE / 2.0f;
				float posY = row * CELL_SIZE + CELL_SIZE / 2.0f;
				text.setPosition(posX, posY);

				win.draw(text);
			}
		}
	}
}

void Game::numberImput(int number)
{
	if (selectCell.x >= 0 && selectCell.x < CELL_SIZE && selectCell.y >= 0 && selectCell.y < CELL_SIZE)
	{
		int row = selectCell.x;
		int col = selectCell.y;

		if (board[row][col] == 0)
		{
			if (number == cope_board[row][col])
			{
				board[row][col] = number;
			}
			else
			{
				hp -= 1;
				damage();
			}
		}
	}

	end();
}

void Game::mouseclick(sf::Vector2i mousePos)
{
	if (mousePos.x >= 0 && mousePos.x < WIN_SIZE && mousePos.y >= 0 && mousePos.y < WIN_SIZE)
	{
		int col = mousePos.x / CELL_SIZE;
		int row = mousePos.y / CELL_SIZE;

		selectCell = sf::Vector2i(row, col);
	}
}

void Game::processEvent()
{
	sf::Event event;
	while (win.pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
		{
			isRunning = false;
		}

		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Escape)
			{
				isRunning = false;
			}

			if (event.key.code >= sf::Keyboard::Num0 && event.key.code <= sf::Keyboard::Num9)
			{
				int number = event.key.code - sf::Keyboard::Num0;
				numberImput(number);
			}

			if (event.key.code >= sf::Keyboard::Numpad0 && event.key.code <= sf::Keyboard::Numpad9)
			{
				int number = event.key.code - sf::Keyboard::Numpad0;
				numberImput(number);
			}
		}

		if (event.type == sf::Event::MouseButtonPressed)
		{
			if (event.mouseButton.button == sf::Mouse::Left)
			{
				sf::Vector2i mousePos(event.mouseButton.x, event.mouseButton.y);
				mouseclick(mousePos);
			}
		}
	}
}

void Game::drawlines()
{
	const int THICK = 6;
	const int THIN = 2;

	for (int row = 0; row < CELL_NUM; row++)
	{
		sf::RectangleShape line;

		if (row % 3 == 0)
		{
			line.setSize(sf::Vector2f(WIN_SIZE, THICK));
			line.setPosition(0, row * CELL_SIZE - THICK / 2);
		}
		else
		{
			line.setSize(sf::Vector2f(WIN_SIZE, THIN));
			line.setPosition(0, row * CELL_SIZE);
		}

		line.setFillColor(sf::Color::Black);
		lines.push_back(line);
	}
	
	for (int col = 0; col < CELL_NUM; col++)
	{
		sf::RectangleShape line;

		if (col % 3 == 0)
		{
			line.setSize(sf::Vector2f(THICK, WIN_SIZE));
			line.setPosition(col * CELL_SIZE - THICK / 2, 0);
		}
		else
		{
			line.setSize(sf::Vector2f(THIN, WIN_SIZE));
			line.setPosition(col * CELL_SIZE,0);
		}

		line.setFillColor(sf::Color::Black);
		lines.push_back(line);
	}
}

void Game::damage()
{
	std::cout << "У вас " << hp << " жизней!" << std::endl;
	if (hp == 0)
	{
		std::cout << "Вы проиграли :(" << std::endl;
		isRunning = false;
	}
}

void Game::end()
{
	for (int row = 0; row < CELL_NUM; row++)
	{
		for (int col = 0; col < CELL_NUM; col++)
		{
			if (board[row][col] == 0)
			{
				return;
			}
		}
	}

	std::cout << "Вы выйграли :)" << std::endl;
	isRunning = false;
}

void Game::render()
{
	win.clear(sf::Color::White);

	for (const auto& line : lines)
	{
		win.draw(line);
	}

	drawnumber();

	if (selectCell.x >= 0 && selectCell.y >= 0) {
		sf::RectangleShape selection;
		selection.setSize(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));
		if (board[selectCell.x][selectCell.y] == 0)
		{
			selection.setPosition(
				selectCell.y * CELL_SIZE + 2,
				selectCell.x * CELL_SIZE + 2
			);

			selection.setFillColor(sf::Color::Transparent);
			selection.setOutlineColor(sf::Color::Red);
			selection.setOutlineThickness(2);
			win.draw(selection);
		}
		else
		{
			std::vector<sf::RectangleShape> selections;
			for (int row = 0; row < CELL_NUM; row++)
			{
				for (int col = 0; col < CELL_NUM; col++)
				{
					if (board[row][col] == board[selectCell.x][selectCell.y])
					{
						selection.setPosition(
							col * CELL_SIZE + 2,
							row * CELL_SIZE + 2
						);

						selection.setFillColor(sf::Color::Transparent);
						selection.setOutlineColor(sf::Color::Green);
						selection.setOutlineThickness(3);

						selections.push_back(selection);
					}
				}
			}

			for (const auto& i : selections)
			{
				win.draw(i);
			}
		}
	}

	win.display();
}

void Game::run()
{
	std::cout << "У вас " << hp << " жизней!" << std::endl;
	while (isRunning && win.isOpen())
	{
		processEvent();
		render();
	}

	if (win.isOpen())
	{
		win.close();
	}
}