#include "Player.h"

// Передаем texture напрямую в конструктор sprite через список инициализации : sprite(texture)
Player::Player(sf::Texture& texture)
    : sprite(texture)
{
    // Метод setTexture() больше не нужен!
    sprite.setScale({ 0.2f, 0.2f });
    sprite.setPosition({ 50.f, 350.f });
}

void Player::moveLeft(float speed)
{
    sprite.move({ -speed,0 });
}

void Player::moveRight(float speed)
{
    sprite.move({ speed,0 });
}

void Player::update()
{
    velocityY += gravity;

    sprite.move({ 0,velocityY });
}

void Player::jump()
{
    velocityY = jumpForce;
}

void Player::draw(sf::RenderTarget& target) const
{
    target.draw(sprite);
}

sf::FloatRect Player::getBounds() const
{
    return sprite.getGlobalBounds();
}

sf::Sprite& Player::getSprite()
{
    return sprite;
}

float Player::getVelocityY() const
{
    return velocityY;
}

void Player::setVelocityY(float value)
{
    velocityY = value;
}

sf::Vector2f Player::getPosition() const {
    return sprite.getPosition();
}

void Player::setPosition(const sf::Vector2f& position) {
    sprite.setPosition(position);
}