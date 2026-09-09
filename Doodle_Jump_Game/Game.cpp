#include "Game.h"
#include <iostream>

Game::Game()
    : window(sf::VideoMode({ 1000,1000 }), "Doodle Jump SFML 3.0"),
    bgSprite(bgTexture),
    player(playerTexture),
    scoreText(font),
    gameOverText(font)
{
    window.setFramerateLimit(60);
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // 1. Загрузка ресурсов
    if (!bgTexture.loadFromFile("GameTexturesData\\back.jpg")) {
        std::cerr << "Error loading background.jpg" << std::endl;
    }
    bgSprite.setTexture(bgTexture, true);
    /*
    if (!blurShader.loadFromFile("Shaders/blur.frag", sf::Shader::Type::Fragment)) {
        std::cerr << "Error loading player blur!" << std::endl;
    }*/

    if (!playerTexture.loadFromFile("GameTexturesData\\level_5.png")) {
        std::cerr << "Error loading player texture!" << std::endl;
    }
    player.getSprite().setTexture(playerTexture, true);
    player.getSprite().setScale({ 0.2f, 0.2f });

    if (!platformTexture.loadFromFile("GameTexturesData\\paltform.png")) {
        std::cerr << "Error loading platformtexture!" << std::endl;
    }

    if (!font.openFromFile("GameTexturesData\\arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
    }

    exitButton.emplace(font);

    exitButton->create(
        font,
        "Exit",
        { 250.f,70.f },
        { 375.f,650.f }
    );

    scoreText.setFont(font);
    gameOverText.setFont(font);

    // 2. Настройка фона
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u bgSize = bgTexture.getSize();
    if (bgSize.x > 0 && bgSize.y > 0) {
        float scaleX = static_cast<float>(windowSize.x) / bgSize.x;
        float scaleY = static_cast<float>(windowSize.y) / bgSize.y;
        bgSprite.setScale({ scaleX, scaleY });
    }

    // 3. Настройка текста очков
    scoreText.setCharacterSize(40);
    scoreText.setFillColor(sf::Color::Black);
    scoreText.setStyle(sf::Text::Bold);
    scoreText.setPosition({ 20.0f, 20.0f });
    scoreText.setString("0");

    // 4. Настройка текста Game Over
    gameOverText.setCharacterSize(50);
    gameOverText.setFillColor(sf::Color::Red);
    gameOverText.setStyle(sf::Text::Bold);
    gameOverText.setString("GAME OVER!\nPress R to Restart");
    gameOverText.setPosition({ 280.0f, 400.0f });

    // 5. Инициализация игрового поля
    restart();
}

void Game::restart() {
    score = 0;
    scoreText.setString("0");
    isGameOver = false;

    // Возвращаем игрока в исходное положение
    player.setPosition({ 50.f, 350.f });
    player.setVelocityY(0.f);

    // Очищаем и заново генерируем платформы
    platforms.clear();

    float startY = 800.0f;
    sf::Sprite startPlatSprite(platformTexture);
    sf::Vector2u platTexSize = platformTexture.getSize();
    if (platTexSize.x > 0 && platTexSize.y > 0) {
        float scaleX = 180.0f / platTexSize.x;
        float scaleY = 60.0f / platTexSize.y;
        startPlatSprite.setScale({ scaleX, scaleY });
    }
    startPlatSprite.setPosition({ 50.0f, startY });
    platforms.push_back(Platform(startPlatSprite, 0));

    float currentY = startY;
    for (int i = 0; i < 5; ++i) {
        currentY -= (150.0f + std::rand() % 50);
        platforms.push_back(spawnPlatform(currentY));
    }
}

Platform Game::spawnPlatform(float startY) {
    int randomLane = std::rand() % 4;
    float xPos = (randomLane * 250.0f) + 50.0f;

    sf::Sprite platformSprite(platformTexture);
    sf::Vector2u textureSize = platformTexture.getSize();
    if (textureSize.x > 0 && textureSize.y > 0) {
        float scaleX = 180.0f / static_cast<float>(textureSize.x);
        float scaleY = 60.0f / static_cast<float>(textureSize.y);
        platformSprite.setScale({ scaleX, scaleY });
    }
    platformSprite.setPosition({ xPos, startY });

    return Platform(platformSprite, randomLane);
}

void Game::run() {
    while (window.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
        }

        if (event->is<sf::Event::Resized>()) {
            sf::Vector2u newSize = window.getSize();
            sf::View view(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(newSize)));
            window.setView(view);

            sf::Vector2u bgSize = bgTexture.getSize();
            if (bgSize.x > 0 && bgSize.y > 0) {
                float newScaleX = static_cast<float>(newSize.x) / bgSize.x;
                float newScaleY = static_cast<float>(newSize.y) / bgSize.y;
                bgSprite.setScale({ newScaleX, newScaleY });
            }
        }
        if (event->is<sf::Event::MouseButtonPressed>())
        {
            sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
            sf::Vector2f mouse = window.mapPixelToCoords(mousePixel);

            if (exitButton && exitButton->isPressed(mouse))
            {
                window.close();
            }
        }
    }
}

void Game::update() {
    sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
    sf::Vector2f mouse = window.mapPixelToCoords(mousePixel);

    if (exitButton)
        exitButton->update(mouse);


    if (isGameOver)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
            restart();

        return;
    }

    // 1. Управление клавиатурой
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        player.moveLeft(speedLeftRight);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        player.moveRight(speedLeftRight);

    // 2. Обновление физики игрока
    player.update();

    // 3. Обработка прыжков от платформ
    sf::FloatRect playerBounds = player.getBounds();

    for (const auto& plat : platforms) {
        sf::FloatRect platformBounds = plat.getHitbox();

        if (playerBounds.findIntersection(platformBounds)) {
            if (player.getVelocityY() > 0.f) {
                if (playerBounds.position.y + playerBounds.size.y <= platformBounds.position.y + 15.0f) {
                    player.jump();
                }
            }
        }
    }

    // 4. "Скроллинг" камеры вверх
    if (player.getPosition().y < 400.f) {
        float deltaY = 400.f - player.getPosition().y;
        player.setPosition({ player.getPosition().x, 400.f });

        for (auto& plat : platforms) {
            plat.sprite.move({ 0.f, deltaY });
        }

        score += static_cast<int>(deltaY / 10.f);
        scoreText.setString(std::to_string(score));
        sf::FloatRect bounds = scoreText.getLocalBounds();

        scoreText.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
            });

        scoreText.setPosition({
            window.getSize().x / 2.f,
            30.f
            });
    }

    // 5. Спавн и удаление заэкранных платформ
    if (!platforms.empty() && platforms.front().sprite.getPosition().y > 1000.0f) {
        platforms.erase(platforms.begin());

        float highestY = platforms.back().sprite.getPosition().y;
        float nextY = highestY - (150.0f + std::rand() % 100);

        platforms.push_back(spawnPlatform(nextY));
    }

    // 6. Телепорт по бокам экрана
    if (player.getPosition().x < -50.f) {
        player.setPosition({ 1000.f, player.getPosition().y });
    }
    if (player.getPosition().x > 1000.f) {
        player.setPosition({ -50.f, player.getPosition().y });
    }

    // 7. Проверка падения -> ВМЕСТО window.close() СТАВИМ ФЛАГ
    if (player.getPosition().y > 1000.0f) {
        isGameOver = true;
    }
}

void Game::render() {
    /*
    sceneTexture.clear();

    sceneTexture.draw(bgSprite);

    for (const auto& plat : platforms)
        sceneTexture.draw(plat.sprite);

    player.draw(sceneTexture);

    sceneTexture.draw(scoreText);

    sceneTexture.display();

    window.clear();

    sf::Sprite scene(sceneTexture.getTexture());
    */

    window.clear();

    window.draw(bgSprite);

    for (const auto& plat : platforms)
    {
        window.draw(plat.sprite);
    }

    player.draw(window);

    window.draw(scoreText);

    if (isGameOver)
    {
        sf::RectangleShape overlay(sf::Vector2f(window.getSize()));
        overlay.setFillColor(sf::Color(0, 0, 0, 170));

        window.draw(overlay);
        window.draw(gameOverText);

        if (exitButton)
        {
            exitButton->draw(window);
        }
    }

    window.display();
}