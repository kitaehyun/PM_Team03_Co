#include <SFML/Graphics.hpp>

#include "SaveManager.h"

#include <string>

static void updateWindowTitle(sf::RenderWindow& window, const GameData& data) {
    window.setTitle(
        "Farm Village Simulator | Day: " + std::to_string(data.day) +
        " | Level: " + std::to_string(data.level) +
        " | Gold: " + std::to_string(data.gold) +
        " | EXP: " + std::to_string(data.exp)
    );
}

int main() {
    SaveManager saveManager("saves/save1.txt");

    GameData data;
    saveManager.load(data);

    sf::RenderWindow window(sf::VideoMode(800, 600), "Farm Village Simulator");
    updateWindowTitle(window, data);

    sf::CircleShape player(40.f);
    player.setFillColor(sf::Color::Green);
    player.setPosition(380.f, 280.f);

    const float speed = 5.f;

    while (window.isOpen()) {
        sf::Event event;

        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                saveManager.save(data);
                window.close();
            }

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::S) {
                    saveManager.save(data);
                    updateWindowTitle(window, data);
                }

                if (event.key.code == sf::Keyboard::G) {
                    data.gold += 10;
                    data.exp += 5;

                    if (data.exp >= 100) {
                        data.exp -= 100;
                        data.level += 1;
                    }

                    updateWindowTitle(window, data);
                }

                if (event.key.code == sf::Keyboard::D) {
                    data.day += 1;
                    updateWindowTitle(window, data);
                }
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            player.move(-speed, 0.f);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            player.move(speed, 0.f);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            player.move(0.f, -speed);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            player.move(0.f, speed);
        }

        window.clear(sf::Color(30, 30, 30));
        window.draw(player);
        window.display();
    }

    return 0;
}
