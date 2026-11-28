#include "game.h"
using namespace sf;
float leftboundary = 450;
float rightboundary = 760;
float downboundary = 550;
float topboundary = 220;

char house[ROWS][26] = 
{
    "GGGGGGGGGGGGGGGGGGGGGGGGG",
    "GGGGGGGGGGGGGGGGGGGGGGGGG",
    "GGGGGGGGGGGGGGGGGGGGGGGGG",
    "GGGGGGG###########WWW###G",
    "GGGGGGG#.......#.......#G",
    "GGGDDGG#...............#G",
    "GGGDDGGE...............#G",
    "GGGDDGGE.......#.......WG",
    "GGGDDGG#.......#.......WG",
    "GGGGGGG#.......#.......#G",
    "GGGGGGG####.####.......#G",
    "GGGGGGG#.......####.####G",
    "GGGGGGG#...............#G",
    "GGGGGGG#...............#G",
    "GGGGGGG#...............#G",
    "GGGGGGG#...............#G",
    "GGGGGGG###########WWW###G",
    "GGGGGGGGGGGGGGGGGGGGGGGGG",
    "GGGGGGGGGGGGGGGGGGGGGGGGG",
    "GGGGGGGGGGGGGGGGGGGGGGGGG"
};

void drawMap(RenderWindow& window) 
{
    RectangleShape tile;
    tile.setSize({ static_cast<float>(TILE_SIZE), static_cast<float>(TILE_SIZE) });

    for (int row = 0; row < ROWS; row++) 
    {
        for (int col = 0; col < COLS; col++) 
        {
            char current_Tile = house[row][col];
            float x = static_cast<float>(col * TILE_SIZE);
            float y = static_cast<float>(row * TILE_SIZE);
            tile.setPosition({ x, y });

            if (current_Tile == 'G')
            {
                tile.setFillColor(sf::Color(80, 150, 65));
            }
            else if (current_Tile == 'P')
            {
                tile.setFillColor(sf::Color(139, 90, 43));

            }
            else if (current_Tile == '.')
            {
                tile.setFillColor(sf::Color(166, 111, 67));
            }
            else if (current_Tile == '#')
            {
                tile.setFillColor(sf::Color(65, 65, 65));
            }
            else if (current_Tile == 'D')
            {
                tile.setFillColor(sf::Color(190, 120, 45));
            }
            else if (current_Tile == 'W')
            {
                tile.setFillColor(sf::Color(80, 160, 210));
            }
            else if (current_Tile == 'E')
            {
                tile.setFillColor(sf::Color(200, 50, 50));
            }
            window.draw(tile);
        }
    }
}

void updateGuard(Guard& guard) 
{
    if (guard.movingVertical) 
    {
        if (guard.movingDown) guard.shape.move({ 0, guard.speed });
        else guard.shape.move({ 0, -guard.speed });
    }
    else 
    {
        if (guard.movingRight) guard.shape.move({ guard.speed, 0 });
        else guard.shape.move({ -guard.speed, 0 });
    }

    float guard_X = guard.shape.getPosition().x;
    float guard_Y = guard.shape.getPosition().y;

    if (guard_Y >= downboundary && guard.movingVertical && guard.movingDown) 
    {
        guard.movingVertical = false;
        guard.movingRight = false;
    }
    else if (guard_X <= leftboundary && !guard.movingVertical)
    {
        guard.movingDown = false;
        guard.movingVertical = true;
    }
    else if (guard_Y <= topboundary && guard.movingVertical)
    {
        guard.movingRight = true;
        guard.movingVertical = false;
    }
    else if (guard_X >= rightboundary && !guard.movingVertical)
    {
        guard.movingVertical = true;
        guard.movingDown = true;
    }
}
