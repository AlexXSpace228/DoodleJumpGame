#pragma once

#include <SFML/Graphics.hpp>

class Player
{
private:
    sf::Sprite sprite;

    float velocityY = 0.f;

    const float gravity = 0.4f;
    const float jumpForce = -14.f;

public:

    Player(sf::Texture& texture);

    void moveLeft(float speed);
    void moveRight(float speed);

    void update();

    void jump();

    void draw(sf::RenderTarget& target) const;

    sf::FloatRect getBounds() const;

    sf::Sprite& getSprite();

    float getVelocityY() const;

    void setVelocityY(float value);

    sf::Vector2f getPosition() const;
    void setPosition(const sf::Vector2f& position);
};