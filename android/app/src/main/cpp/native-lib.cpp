
#include <SFML/Graphics.hpp>

int main(int argc, char* argv[])
{
    sf::RenderWindow window(
        sf::VideoMode::getDesktopMode(),
        "Eclipse Android Test",
        sf::Style::Fullscreen
    );

    window.setFramerateLimit(60);
    window.setView(sf::View(sf::FloatRect(0.f, 0.f, 800.f, 600.f)));

    sf::CircleShape circle(80.f);
    circle.setOrigin(80.f, 80.f);
    circle.setPosition(400.f, 300.f);
    circle.setFillColor(sf::Color::Green);

    while (window.isOpen())
    {
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::TouchBegan)
                circle.setFillColor(sf::Color::Red);

            if (event.type == sf::Event::TouchEnded)
                circle.setFillColor(sf::Color::Green);
        }

        if (!window.isOpen())
            break;

        window.clear(sf::Color::Black);
        window.draw(circle);
        window.display();
    }

    return 0;
}
