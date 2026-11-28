#include "game.h"

int score = 0;
bool hasTreasure = false;

int loadHighScore() 
{
    ifstream in("highscore.txt");
    int highscore = 0;
    if (in) in >> highscore;
    return highscore;
}

void saveHighScore(int s)
{
    if (s > loadHighScore()) 
    {
        ofstream out("highscore.txt");
        out << s;
    }
}

void addScore(int points) { score += points; }

void gameOver(GameState& state)
{
    saveHighScore(score);
    state = GAME_OVER;
}

void winLevel(GameState& state) 
{
    saveHighScore(score);
    state = WIN;
}

void drawText(sf::RenderWindow& w, sf::Font& f, string str, unsigned int size,float x, float y, sf::Color c)
{
    sf::Text t(f, str, size);
    t.setPosition({ x, y });
    t.setFillColor(c);
    w.draw(t);
}

void resetGame(Player& thief, collectible item[3], Guard& guard)
{
    score = 0;
    hasTreasure = false;
    initPlayer(thief, 6.5, 4);

    item[0].collected = false;
    item[1].collected = false;
    item[2].collected = false;

    guard.shape.setPosition({ 500, 550 });
    guard.movingRight = true;
    guard.movingDown = true;
    guard.movingVertical = false;
}

int main() 
{
    sf::RenderWindow window(sf::VideoMode({ 1000u, 800u }), "Midnight Thief");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) return -1;
    sf::Texture coinTexture;
    sf::Texture jewelleryTexture;
    sf::Texture treasureTexture;
    if (!coinTexture.loadFromFile("images/coin.png"))
    {
        return -1;
    }
    if (!jewelleryTexture.loadFromFile("images/jewellery.png"))
    {
        return -1;
    }
    if (!treasureTexture.loadFromFile("images/treasure.png"))
    {
        return -1;
    }
    sf::Sprite coinSprite(coinTexture);
    sf::Sprite jewellerySprite(jewelleryTexture);
    sf::Sprite treasureSprite(treasureTexture);

    coinSprite.setScale({ 0.06f, 0.06f });
    jewellerySprite.setScale({ 0.06f, 0.06f });
    treasureSprite.setScale({ 0.06f, 0.06f });

    GameState state = MENU;
    const int OPTIONS = 3;
    string labels[OPTIONS] = { "Play", "High Scores", "Exit" };
    int selected = 0;

    Player thief;
    initPlayer(thief, 5, 20);
    sf::Clock moveClock;

    collectible item[3];
    item[0].type = COIN;
    item[1].type = JEWELLERY;
    item[2].type = TREASURE;

    for (int i = 0; i < 3; i++)
    {
        item[i].shape.setRadius(12);
        item[i].collected = false;
        if (item[i].type == COIN) item[i].shape.setFillColor(sf::Color::Yellow);
        else if (item[i].type == JEWELLERY) item[i].shape.setFillColor(sf::Color::Cyan);
        else if (item[i].type == TREASURE) item[i].shape.setFillColor(sf::Color::Magenta);
    }

    item[0].shape.setPosition({ 860, 200 });
    item[1].shape.setPosition({ 500, 350 });
    item[2].shape.setPosition({ 600, 600 });

    coinSprite.setPosition({ 860, 200 });
    jewellerySprite.setPosition({ 500, 350 });
    treasureSprite.setPosition({ 600, 587 });

    Guard guard;
    guard.shape.setSize({ 30, 35 });
    guard.shape.setFillColor(sf::Color::Red);
    guard.shape.setPosition({ 500, 550 });
    guard.speed = 2.0f;
    guard.movingRight = true;
    guard.movingDown = true;
    guard.movingVertical = false;

    while (window.isOpen()) 
    {
        while (const std::optional event = window.pollEvent()) 
        {
            if (event->is<sf::Event::Closed>()) window.close();

            if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) 
            {
                sf::Keyboard::Key k = keyEvent->code;

                if (state == MENU)
                {
                    if (k == sf::Keyboard::Key::Up)
                    {
                        selected = (selected - 1 + OPTIONS) % OPTIONS;
                    }if (k == sf::Keyboard::Key::Down) selected = (selected + 1) % OPTIONS;
                    if (k == sf::Keyboard::Key::Enter)
                    {
                        if (selected == 0) 
                        {
                            resetGame(thief, item, guard);
                            moveClock.restart();
                            state = PLAYING;
                        }
                        if (selected == 1)
                        {
                            state = HIGHSCORES;
                        }
                        if (selected == 2)
                        {
                            window.close();
                        }
                    }
                }
                else if (state == GAME_OVER || state == WIN || state == HIGHSCORES)
                {
                    if (k == sf::Keyboard::Key::Enter)
                    {
                        state = MENU;
                    }
                }
            }
        }

        if (state == PLAYING) 
        {
            movePlayer(thief, house, moveClock);
            updateGuard(guard);

            sf::FloatRect playerBounds(
                { float(thief.col * TILE_SIZE + 5),
                  float(thief.row * TILE_SIZE + 5) },
                { 30, 30 });

            for (int i = 0; i < 3; i++)
            {
                if (!item[i].collected)
                {
                    sf::FloatRect itemBounds = item[i].shape.getGlobalBounds();
                    if (playerBounds.findIntersection(itemBounds))
                    {
                        item[i].collected = true;
                        addScore(10);
                        if (item[i].type == TREASURE)
                        {
                            hasTreasure = true;
                            thief.hasSpecialLoot = true;
                        }
                    }
                }
            }

            sf::FloatRect guardBounds = guard.shape.getGlobalBounds();
            if (playerBounds.findIntersection(guardBounds))
            {
                gameOver(state);
            }
            if (hasTreasure && house[thief.row][thief.col] == 'D')
            {
                winLevel(state);
            }
        }

        window.clear(sf::Color(15, 15, 30));

        if (state == MENU)
        {
            drawText(window, font, "MIDNIGHT THIEF", 56, 180, 80);
            for (int i = 0; i < OPTIONS; i++)
                drawText(window, font, labels[i], 34, 320, 250 + i * 60,
                    i == selected ? sf::Color::Yellow : sf::Color::White);
        }
        else if (state == PLAYING) 
        {
            drawMap(window);
            for (int i = 0; i < 3; i++)
            {
                if (!item[i].collected)
                {
                    if (item[i].type == COIN)
                    {
                        window.draw(coinSprite);
                    }

                    else if (item[i].type == JEWELLERY)
                    {
                        window.draw(jewellerySprite);
                    }
                    else if (item[i].type == TREASURE)
                    {
                        window.draw(treasureSprite);
                    }
                }
            }
            window.draw(guard.shape);
            drawPlayer(window, thief);
            drawText(window, font, "Score: " + to_string(score), 26, 25, 20);
            if (hasTreasure)
            {
                drawText(window, font, "Treasure: found! Go to the door", 26, 300, 20, sf::Color::Green);
            }
            else
            {
                drawText(window, font, "Treasure: not found yet", 26, 300, 20);
            }
        }
        else if (state == GAME_OVER) 
        {
            drawText(window, font, "GAME OVER", 64, 220, 130, sf::Color::Red);
            drawText(window, font, "You were caught by the guard!", 28, 230, 230);
            drawText(window, font, "Score: " + to_string(score), 34, 320, 290);
            drawText(window, font, "High Score: " + to_string(loadHighScore()), 30, 300, 350);
            drawText(window, font, "Press Enter for menu", 26, 280, 450);
        }
        else if (state == WIN) 
        {
            drawText(window, font, "YOU WIN!", 64, 250, 130, sf::Color::Green);
            drawText(window, font, "You stole the treasure and escaped!", 28, 190, 230);
            drawText(window, font, "Score: " + to_string(score), 34, 320, 290);
            drawText(window, font, "High Score: " + to_string(loadHighScore()), 30, 300, 350);
            drawText(window, font, "Press Enter for menu", 26, 280, 450);
        }
        else if (state == HIGHSCORES)
        {
            drawText(window, font, "HIGH SCORE", 56, 220, 120);
            drawText(window, font, to_string(loadHighScore()), 64, 360, 260, sf::Color::Yellow);
            drawText(window, font, "Press Enter for menu", 26, 280, 450);
        }

        window.display();
    }

    return 0;
}
