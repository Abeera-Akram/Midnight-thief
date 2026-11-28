#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <fstream>
#include <string>

using namespace std;

const int ROWS = 20;
const int COLS = 25;
const int TILE_SIZE = 40;

struct Player {
    int row;
    int col;
    int score;
    bool hasSpecialLoot;
    char direction;
};

struct collectible {
    sf::CircleShape shape;
    bool collected = false;
    int type;
};

struct Guard {
    sf::RectangleShape shape;
    float speed;
    bool movingRight;
    bool movingDown;
    bool movingVertical;
};

const int COIN = 1;
const int JEWELLERY = 2;
const int TREASURE = 3;

enum GameState { MENU, PLAYING, GAME_OVER, WIN, HIGHSCORES };

extern char house[ROWS][26];
extern float leftboundary;
extern float rightboundary;
extern float downboundary;
extern float topboundary;
extern int score;
extern bool hasTreasure;

void initPlayer(Player& p, int startRow, int startCol);
bool canMoveTo(char map[ROWS][26], int nextRow, int nextCol);
void movePlayer(Player& p, char map[ROWS][26], sf::Clock& moveClock);
void drawPlayer(sf::RenderWindow& window, Player p);

void drawMap(sf::RenderWindow& window);
void updateGuard(Guard& guard);

int loadHighScore();
void saveHighScore(int s);
void addScore(int points);
void gameOver(GameState& state);
void winLevel(GameState& state);
void drawText(sf::RenderWindow& w, sf::Font& f, string str, unsigned int size,
    float x, float y, sf::Color c = sf::Color::White);
void resetGame(Player& thief, collectible item[3], Guard& guard);
