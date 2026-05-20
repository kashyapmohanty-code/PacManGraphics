#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

const int TILE_SIZE = 32; 
const int WIDTH = 19;
const int HEIGHT = 10;

enum GameState { MENU, PLAYING, GAME_OVER };

std::string originalMaze[HEIGHT] = {
    "###################",
    "#........#........#",
    "#.####...#...####.#",
    "#.................#",
    "#.###.#####.###...#",
    "#........#........#",
    "#.####...#...####.#",
    "#.................#",
    "#........#........#",
    "###################"
};

std::string maze[HEIGHT]; 

int main() {
    sf::RenderWindow window(sf::VideoMode(WIDTH * TILE_SIZE, HEIGHT * TILE_SIZE + 40), "Pacman Advanced Edition");
    window.setFramerateLimit(10); 

    sf::Font font;
    // We use lowercase "arial.ttf" to match your main copied file
    if (!font.loadFromFile("arial.ttf")) {
        std::cout << "Error loading arial.ttf!" << std::endl;
        return -1;
    }

    sf::Text menuText("PACMAN GAME\n\nPress ENTER to Start\nPress ESC to Exit", font, 24);
    menuText.setFillColor(sf::Color::Yellow);
    menuText.setPosition(150, 100);

    sf::Text gameOverText("", font, 24);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setPosition(100, 80);

    sf::Text hudText("", font, 18);
    hudText.setFillColor(sf::Color::White);
    hudText.setPosition(15, HEIGHT * TILE_SIZE + 8);

    sf::RectangleShape wallBlock(sf::Vector2f(TILE_SIZE - 2, TILE_SIZE - 2));
    wallBlock.setFillColor(sf::Color::Blue);

    sf::CircleShape foodPellet(4.0f);
    foodPellet.setFillColor(sf::Color::White);

    sf::CircleShape pacmanFigure(TILE_SIZE / 2.0f - 2);
    pacmanFigure.setFillColor(sf::Color::Yellow);

    sf::CircleShape ghostFigure(TILE_SIZE / 2.0f - 2);
    ghostFigure.setFillColor(sf::Color::Red);

    GameState currentState = MENU;
    int pacX = 1, pacY = 1;
    int ghostX = 17, ghostY = 8;
    int score = 0;
    int highScore = 0;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            
            if (event.type == sf::Event::KeyPressed) {
                if (currentState == MENU) {
                    if (event.key.code == sf::Keyboard::Enter) {
                        for(int i = 0; i < HEIGHT; i++) {
                            maze[i] = originalMaze[i];
                        }
                        pacX = 1; pacY = 1;
                        ghostX = 17; ghostY = 8;
                        score = 0;
                        currentState = PLAYING;
                    }
                    if (event.key.code == sf::Keyboard::Escape) {
                        window.close();
                    }
                }
                else if (currentState == GAME_OVER) {
                    if (event.key.code == sf::Keyboard::R) {
                        currentState = MENU; 
                    }
                }
            }
        }

        if (currentState == PLAYING) {
            int newX = pacX, newY = pacY;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) newX--;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) newX++;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) newY--;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) newY++;

            if (maze[newY][newX] != '#') { 
                pacX = newX; 
                pacY = newY; 
            }

            if (maze[pacY][pacX] == '.') {
                score += 10;
                maze[pacY][pacX] = ' '; 
                if (score > highScore) {
                    highScore = score; 
                }
            }

            int newGX = ghostX, newGY = ghostY;
            if (pacX < ghostX) newGX--; 
            else if (pacX > ghostX) newGX++;
            else if (pacY < ghostY) newGY--; 
            else if (pacY > ghostY) newGY++;

            if (maze[newGY][newGX] != '#') { 
                ghostX = newGX; 
                ghostY = newGY; 
            }

            if (pacX == ghostX && pacY == ghostY) {
                gameOverText.setString("GAME OVER!\nFinal Score: " + std::to_string(score) + "\n\nPress 'R' to Play Again");
                currentState = GAME_OVER;
            }
        }

        window.clear(sf::Color::Black);

        if (currentState == MENU) {
            window.draw(menuText);
        } 
        else if (currentState == PLAYING) {
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    if (maze[i][j] == '#') {
                        wallBlock.setPosition(j * TILE_SIZE, i * TILE_SIZE);
                        window.draw(wallBlock);
                    } else if (maze[i][j] == '.') {
                        foodPellet.setPosition((j * TILE_SIZE) + (TILE_SIZE / 2.0f) - 4, (i * TILE_SIZE) + (TILE_SIZE / 2.0f) - 4);
                        window.draw(foodPellet);
                    }
                }
            }
            
            pacmanFigure.setPosition(pacX * TILE_SIZE + 2, pacY * TILE_SIZE + 2);
            ghostFigure.setPosition(ghostX * TILE_SIZE + 2, ghostY * TILE_SIZE + 2);
            
            window.draw(pacmanFigure);
            window.draw(ghostFigure);

            hudText.setString("Score: " + std::to_string(score) + "        High Score: " + std::to_string(highScore));
            window.draw(hudText);
        } 
        else if (currentState == GAME_OVER) {
            window.draw(gameOverText);
        }

        window.display();
    }

    return 0;
}