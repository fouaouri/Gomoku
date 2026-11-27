
#include <SFML/Graphics.hpp>
#include <optional>
#include <cmath>
#include <iostream>

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({1800, 1000}),
        "Gomoku"
    );

    const float boardSize = 800.f;
    const float startX = 500.f;
    const float startY = 100.f;
    const int gridSize = 19;
    const float spacing = boardSize / (gridSize - 1);

    int board[19][19] = {};

    int currentPlayer = 1;

    // Board
    sf::RectangleShape square({boardSize, boardSize});
    square.setFillColor(sf::Color(210, 180, 140));
    square.setPosition({startX, startY});

    // Grid lines
    sf::RectangleShape line;
    line.setFillColor(sf::Color(40, 30, 20));

    // Stones
    sf::CircleShape stone(18.f);
    stone.setOrigin({18.f, 18.f});

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    int x = mouse->position.x;
                    int y = mouse->position.y;

                    if (x >= startX && x <= startX + boardSize &&
                        y >= startY && y <= startY + boardSize)
                    {
                        int col = std::lround((x - startX) / spacing);
                        int row = std::lround((y - startY) / spacing);

                        if (row < gridSize && col < gridSize)
                        {
                            std::cout << "Row: " << row
                                      << ", Col: " << col << '\n';

                            if (board[row][col] == 0)
                            {
                                board[row][col] = currentPlayer;

                                currentPlayer = (currentPlayer == 1) ? 2 : 1;
                            }
                        }
                    }
                }
            }
        }

        window.clear(sf::Color(139, 90, 43));

        window.draw(square);

        for (int i = 0; i < gridSize; i++)
        {
            float x = startX + i * spacing;
            line.setSize({2.f, boardSize});
            line.setPosition({x, startY});
            window.draw(line);
        }

        for (int i = 0; i < gridSize; i++)
        {
            float y = startY + i * spacing;
            line.setSize({boardSize, 2.f});
            line.setPosition({startX, y});
            window.draw(line);
        }

        for (int row = 0; row < gridSize; row++)
        {
            for (int col = 0; col < gridSize; col++)
            {
                if (board[row][col] == 0)
                    continue;

                stone.setFillColor(
                    board[row][col] == 1
                    ? sf::Color::Black
                    : sf::Color::White
                );

                stone.setPosition({
                    startX + col * spacing,
                    startY + row * spacing
                });

                window.draw(stone);
            }
        }

        window.display();
    }

    return 0;
}
