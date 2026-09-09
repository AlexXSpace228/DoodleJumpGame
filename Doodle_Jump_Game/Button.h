#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Button
{
public:

    Button(const sf::Font& font)
        : text(font)
    {
    }

    void update(sf::Vector2f mousePos);
    void draw(sf::RenderWindow& window);

    bool isPressed(sf::Vector2f mousePos) const;

    void setText(const std::string& str);
    void setPosition(sf::Vector2f pos);
    void setEnabled(bool value);
    void setVisible(bool value);

    void create(
        const sf::Font& font,
        const std::string& title,
        sf::Vector2f size,
        sf::Vector2f position
    );

private:

    sf::RectangleShape body;
    sf::Text text;

    bool hovered = false;
    bool enabled = true;
    bool visible = true;
};