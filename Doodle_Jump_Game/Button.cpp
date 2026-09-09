#include "Button.h"

void Button::create(const sf::Font& font,
    const std::string& title,
    sf::Vector2f size,
    sf::Vector2f position)
{
    body.setSize(size);
    body.setPosition(position);

    body.setFillColor(sf::Color(70, 70, 70));
    body.setOutlineThickness(3.f);
    body.setOutlineColor(sf::Color::White);

    text.setString(title);
    text.setCharacterSize(30);
    text.setFillColor(sf::Color::White);

    sf::FloatRect textBounds = text.getLocalBounds();

    text.setOrigin({
        textBounds.position.x + textBounds.size.x / 2.f,
        textBounds.position.y + textBounds.size.y / 2.f
        });

    text.setPosition({
        position.x + size.x / 2.f,
        position.y + size.y / 2.f
        });
}

void Button::update(sf::Vector2f mousePos)
{
    if (!enabled || !visible)
        return;

    hovered = body.getGlobalBounds().contains(mousePos);

    if (hovered)
        body.setFillColor(sf::Color(100, 100, 100));
    else
        body.setFillColor(sf::Color(70, 70, 70));
}

void Button::draw(sf::RenderWindow& window)
{
    if (!visible)
        return;

    window.draw(body);
    window.draw(text);
}

bool Button::isPressed(sf::Vector2f mousePos) const
{
    if (!enabled || !visible)
        return false;

    return body.getGlobalBounds().contains(mousePos);
}

void Button::setText(const std::string& str)
{
    text.setString(str);

    sf::FloatRect textBounds = text.getLocalBounds();
    sf::FloatRect bodyBounds = body.getGlobalBounds();

    text.setOrigin({
        textBounds.position.x + textBounds.size.x / 2.f,
        textBounds.position.y + textBounds.size.y / 2.f
        });

    text.setPosition({
        bodyBounds.position.x + bodyBounds.size.x / 2.f,
        bodyBounds.position.y + bodyBounds.size.y / 2.f
        });
}

void Button::setPosition(sf::Vector2f pos)
{
    body.setPosition(pos);

    sf::FloatRect bodyBounds = body.getGlobalBounds();

    text.setPosition({
        bodyBounds.position.x + bodyBounds.size.x / 2.f,
        bodyBounds.position.y + bodyBounds.size.y / 2.f
        });
}

void Button::setEnabled(bool value)
{
    enabled = value;
}

void Button::setVisible(bool value)
{
    visible = value;
}