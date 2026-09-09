#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <optional>

#include "Player.h"
#include "Button.h"

struct Platform {
    sf::Sprite sprite;
    int lane = 0;

    Platform(const sf::Sprite& spr, int laneIndex)
        : sprite(spr), lane(laneIndex) {
    }

    sf::FloatRect getHitbox() const {
        return sprite.getGlobalBounds();
    }
};

class Game {
private:

    sf::RenderWindow window;
    std::optional<Button> exitButton;

    // Ресурсы
    sf::Texture bgTexture;
    sf::Texture playerTexture;
    sf::Texture platformTexture;
    sf::Font font;

    /// Постобработка
    ///sf::RenderTexture sceneTexture;
    ///sf::Shader blurShader;

    // Игровые объекты
    sf::Sprite bgSprite;
    Player player;
    std::vector<Platform> platforms;
    sf::Text scoreText;
    sf::Text gameOverText; // <-- Новый текст при поражении

    // Параметры игры
    int score = 0;
    float speedLeftRight = 12.0f;
    bool isGameOver = false; // <-- Флаг состояния игры

    void processEvents();
    void update();
    void render();
    void restart(); // <-- Метод сброса игры
    Platform spawnPlatform(float startY);

public:
    Game();
    void run();
};