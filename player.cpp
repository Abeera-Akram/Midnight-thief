#include "game.h"

void initPlayer(Player& p, int startRow, int startCol)
{
    p.row = startRow;
    p.col = startCol;
    p.score = 0;
    p.hasSpecialLoot = false;
    p.direction = 'D';
}

bool canMoveTo(char map[ROWS][26], int nextRow, int nextCol) 
{
    if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLS)
    {
        return false;
    }
    if (map[nextRow][nextCol] == '#' || map[nextRow][nextCol] == 'W')
    {
        return false;
    }
    return true;
}

void movePlayer(Player& p, char map[ROWS][26], sf::Clock& moveClock)
{
    if (moveClock.getElapsedTime().asSeconds() < 0.14f)
        return;

    int nextRow = p.row;
    int nextCol = p.col;
    bool keyPressed = false;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) 
    {
        nextRow--;
        p.direction = 'U';
        keyPressed = true;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) 
    {
        nextRow++;
        p.direction = 'D';
        keyPressed = true;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        nextCol--;
        p.direction = 'L';
        keyPressed = true;
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        nextCol++;
        p.direction = 'R';
        keyPressed = true;
    }

    if (keyPressed)
    {
        if (canMoveTo(map, nextRow, nextCol)) {
            p.row = nextRow;
            p.col = nextCol;
        }
        moveClock.restart();
    }
}

void drawPlayer(sf::RenderWindow& window, Player p)
{
    float baseX = static_cast<float>(p.col * TILE_SIZE);
    float baseY = static_cast<float>(p.row * TILE_SIZE);

    sf::CircleShape thief(TILE_SIZE / 2.0f - 5);
    thief.setFillColor(sf::Color(30, 30, 40));
    thief.setOutlineThickness(3);
    thief.setOutlineColor(sf::Color::Cyan);
    thief.setPosition({ baseX + 5, baseY + 5 });
    window.draw(thief);

    sf::CircleShape faceDot(5);
    faceDot.setFillColor(sf::Color::Yellow);

    float dotX = baseX + (TILE_SIZE / 2.0f) - 5;
    float dotY = baseY + (TILE_SIZE / 2.0f) - 5;

    if (p.direction == 'U') dotY -= 12;
    else if (p.direction == 'D') dotY += 12;
    else if (p.direction == 'L') dotX -= 12;
    else if (p.direction == 'R') dotX += 12;

    faceDot.setPosition({ dotX, dotY });
    window.draw(faceDot);
}
