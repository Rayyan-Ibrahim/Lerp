#include <SFML/Graphics.hpp>
#include <iostream>
#include <sstream>

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "LERP Visual");

    // Moving object
    sf::CircleShape mover(10);
    mover.setFillColor(sf::Color::Red);

    // Points
    sf::CircleShape pointA(8), pointB(8);
    pointA.setFillColor(sf::Color::Green);
    pointB.setFillColor(sf::Color::Blue);

    sf::Vector2f posA, posB;
    bool hasA = false, hasB = false;

    float t = 0.0f;
    float speed = 0.5f;
    bool moving = false;

    // Line between A and B
    sf::Vertex line[2];

    // Font for displaying t
    sf::Font font;
    if (!font.openFromFile("arial.ttf"))
    {
        std::cout << "Font not found!\n";
        return -1;
    }

    sf::Text text(font);
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::Black);
    text.setPosition({10, 10});

    while (window.isOpen())
    {
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (event->is<sf::Event::MouseButtonPressed>())
            {
                auto mouse = event->getIf<sf::Event::MouseButtonPressed>();
                sf::Vector2f clickPos = sf::Vector2f(mouse->position);

                // First click → set A
                if (!hasA)
                {
                    posA = clickPos;
                    pointA.setPosition(posA);
                    mover.setPosition(posA);
                    hasA = true;
                    std::cout << "Point A set\n";
                }
                // Second click → set B and start
                else if (!hasB)
                {
                    posB = clickPos;
                    pointB.setPosition(posB);
                    hasB = true;

                    t = 0.0f;
                    moving = true;

                    std::cout << "Point B set, starting LERP\n";
                }
                // Third click → reset everything
                else
                {
                    hasA = false;
                    hasB = false;
                    moving = false;
                    std::cout << "Reset\n";
                }
            }
        }

        // LERP movement
        if (moving)
        {
            t += speed * 0.01f;

            if (t >= 1.0f)
            {
                t = 1.0f;
                moving = false;
            }

            sf::Vector2f position = posA + t * (posB - posA);
            mover.setPosition(position);
        }

        // Update line
        if (hasA && hasB)
        {
            line[0].position = posA;
            line[1].position = posB;
            line[0].color = sf::Color::Black;
            line[1].color = sf::Color::Black;
        }

        // Show t value
        std::stringstream ss;
        ss << "t = " << t;
        text.setString(ss.str());

        window.clear(sf::Color::White);

        if (hasA) window.draw(pointA);
        if (hasB) window.draw(pointB);
        if (hasA && hasB) window.draw(line, 2, sf::PrimitiveType::Lines);

        window.draw(mover);
        window.draw(text);

        window.display();
    }
}