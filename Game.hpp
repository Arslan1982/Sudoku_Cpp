#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <array>

class Game
{
private:
	sf::RenderWindow win;

	bool isRunning;

	const int CELL_NUM = 9;
	const int CELL_SIZE = 100;
	const int WIN_SIZE = CELL_NUM * CELL_SIZE;

	int hp;

	std::vector<sf::RectangleShape> lines;

	std::array<std::array<int, 9>, 9> board;

	std::array<std::array<int, 9>, 9> cope_board;

	sf::Font font;

	sf::Vector2i selectCell;

	void drawboard();
	bool solveSudoku(int row, int col);

	void damage();
	void end();

	void drawnumber();
	void drawlines();

	void mouseclick(sf::Vector2i mousePos);
	void numberImput(int number);

	bool myCheck(int number, int row, int col);

	void processEvent();
	void render();

public:
	Game();

	void run();
};