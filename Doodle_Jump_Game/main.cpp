#include <SFML/Graphics.hpp>
#include "service.h"
#include <iostream>
#include <vector>  // Для создания списка платформ
#include <cstdlib> // Для случайных чисел (rand)
#include <ctime>

struct Platform
{
    Platform() = default;
    sf::Sprite sprite;
    int lane;

    // Функция, которая на лету возвращает хитбокс платформы
    sf::FloatRect getHitbox() const {
        // Вы можете вернуть глобальные границы спрайта
        return sprite.getGlobalBounds();

        // Либо, если нужен кастомный хитбокс (например, только верхняя грань):
        // return sf::FloatRect({sprite.getPosition().x, sprite.getPosition().y}, {180.0f, 60.0f});
    }
};

Platform spawnPlatform(sf::Texture& texture, float startY)
{
    int randomLane = std::rand() % 4;
    float xPos = (randomLane * 250.0f) + 50.0f;
    sf::Sprite platformSprite(texture);
    // 1. Получаем исходный размер картинки в пикселях
    sf::Vector2u textureSize = texture.getSize();
    // 2. Высчитываем масштаб, чтобы получить ровно 180 в длину и 60 в ширину
    float scaleX = 180.0f / textureSize.x;
    float scaleY = 60.0f / textureSize.y;
    platformSprite.setScale({ scaleX, scaleY });

    platformSprite.setPosition({ xPos, startY });

    return Platform{ platformSprite, randomLane };
}

int main()
{
    //пренастройка
    sf::RenderWindow window(sf::VideoMode({ 1000, 1000 }), "SFML works!");
    window.setFramerateLimit(60); // Ограничиваем ФПС
    float speed_of_FALL_UP = 12.0f;
    float speed_left_right = 12.0f;

    int SCORE = 0;



    /////////////////////////////////
    ////////ЗАГРУЗКА ТЕКСТУР/////////
    /////////////////////////////////
    // 1. Загружаем Texture фона
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("E:\\Documents\\GitHub\\DoodleJumpGame\\Doodle_Jump_Game\\GameTexturesData\\back.jpg"))
    {
        std::cout << "Error loading background.png" << std::endl;
        return -1;
    }
    sf::Sprite backgroundSprite(backgroundTexture);
    // 2. Загружаем Texture главного героя
    sf::Texture tungtungtung_sahur_texture;
    if (!tungtungtung_sahur_texture.loadFromFile(sahur_Texture_level_paths[0])) {
        std::cerr << "tungtungtung_sahur load BAD!" << std::endl;
    }
    sf::Sprite sahur(tungtungtung_sahur_texture);
    sahur.setPosition({ 50.0f, 350.0f });
    sahur.setScale({ 0.2f, 0.2f }); // фиксированный масштаб героя
    // 3. Загружаем Texture платформы
    sf::Texture platformtexture;
    if (!platformtexture.loadFromFile("E:\\Documents\\GitHub\\DoodleJumpGame\\Doodle_Jump_Game\\GameTexturesData\\paltform.png")) {
        std::cout << "platformtexture load BAD!" << std::endl;
    }

    // растяжение фона на все окно
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u textureSize = backgroundTexture.getSize();
    float scaleX = static_cast<float>(windowSize.x) / textureSize.x;
    float scaleY = static_cast<float>(windowSize.y) / textureSize.y;
    backgroundSprite.setScale({ scaleX, scaleY });
    




    // Инициализируем рандом текущим временем
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // Создаем вектор для хранения активных платформ
    std::vector<Platform> platforms;

    float currentY = 800.0f;
    
    float StartyPos = 800.0f;
    float StartxPos = 50.0f;
    sf::Sprite platformSprite(platformtexture);
    sf::Vector2u textureSizeS = platformtexture.getSize();
    float scaleXX = 180.0f / textureSizeS.x;
    float scaleYY = 60.0f / textureSizeS.y;
    platformSprite.setScale({ scaleXX, scaleYY });
    platformSprite.setPosition({ StartxPos, StartyPos });
    platforms.push_back(Platform{ platformSprite, 0 });

    for (int i = 0; i < 5; ++i) // Создадим сразу 6 платформ для старта
    {
        platforms.push_back(spawnPlatform(platformtexture, currentY));
        // Каждая следующая платформа на 150-200 пикселей выше предыдущей
        currentY -= (150.0f + std::rand() % 50);
    }





    /////////////////////////////////
    //////// НАСТРОЙКА ТЕКСТА ////////
    /////////////////////////////////

    sf::Font font;
    // В SFML 3.0 вместо loadFromFile используется openFromFile
    if (!font.openFromFile("E:\\Documents\\GitHub\\DoodleJumpGame\\Doodle_Jump_Game\\GameTexturesData\\arial.ttf"))
    {
        std::cout << "Error loading font!" << std::endl;
        return -1;
    }

    sf::Text scoreText(font);
    scoreText.setCharacterSize(40);            // Размер шрифта в пикселях
    scoreText.setFillColor(sf::Color::Black);  // Цвет текста (выбери контрастный к фону)
    scoreText.setStyle(sf::Text::Bold);        // Жирный шрифт
    scoreText.setPosition({ 20.0f, 20.0f });   // Позиция на экране (левый верхний угол)





    float playerVelocityY = 0.0f;  // Скорость персонажа по вертикали
    const float gravity = 0.4f;    // Сила притяжения (чем больше, тем тяжелее персонаж)
    const float jumpForce = -14.0f; // Сила прыжка (минус, так как в SFML ось Y направлена вниз)

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            // Вот этот блок ловит изменение размеров окна мышкой
            if (event->is<sf::Event::Resized>())
            {
                // Получаем новый актуальный размер окна
                sf::Vector2u newSize = window.getSize();

                // ШАГ 1: Обновляем камеру окна. Теперь человечек НЕ БУДЕТ искажаться при изменении окна
                sf::View view(sf::FloatRect({ 0.f, 0.f }, sf::Vector2f(newSize)));
                window.setView(view);

                // ШАГ 2: Пересчитываем масштаб для фона, чтобы он по-прежнему закрывал всё окно
                sf::Vector2u bgSize = backgroundTexture.getSize();
                float newScaleX = static_cast<float>(newSize.x) / bgSize.x;
                float newScaleY = static_cast<float>(newSize.y) / bgSize.y;
                backgroundSprite.setScale({ newScaleX, newScaleY });
            }
        }

        //.move({ 0.f, speed_of_FALL_UP });

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) { sahur.move({ -speed_left_right, 0.f }); }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) { sahur.move({ speed_left_right, 0.f }); }
        // 1. Применяем гравитацию к персонажу
        playerVelocityY += gravity;
        sahur.move({ 0.f, playerVelocityY });

        // 2. Обработка хитбоксов платформ
        sf::FloatRect playerBounds = sahur.getGlobalBounds();

        for (const auto& plat : platforms) {
            sf::FloatRect platformBounds = plat.getHitbox();

            // В SFML 3.0 используем findIntersection вместо intersects
            if (playerBounds.findIntersection(platformBounds)) {
                // КРИТИЧЕСКОЕ УСЛОВИЕ: прыгаем, только если персонаж падает СВЕРХУ ВНИЗ
                if (playerVelocityY > 0.0f) {
                    // Защита от "прилипания" сбоку: проверяем, что ноги персонажа 
                    // находятся чуть выше или на уровне верхней границы платформы
                    if (playerBounds.position.y + playerBounds.size.y <= platformBounds.position.y + 15.0f) {
                        playerVelocityY = jumpForce; // Отталкиваемся!
                    }
                }
            }
        }
        // 3. Скроллинг камеры вверх
        if (sahur.getPosition().y < 400.0f) {
            // Высчитываем, насколько глубоко персонаж продвинулся вверх
            float deltaY = 400.0f - sahur.getPosition().y;

            // Возвращаем персонажа на "безопасную" высоту
            sahur.setPosition({ sahur.getPosition().x, 400.0f });

            // Сдвигаем все активные платформы вниз
            for (auto& plat : platforms) {
                plat.sprite.move({ 0.f, deltaY });
            }

            // Начисляем очки за продвижение вверх
            SCORE += static_cast<int>(deltaY / 10.f);
            scoreText.setString("Score: " + std::to_string(SCORE));
        }

        // 4. Удаление старых платформ и генерация новых (твой код, но теперь автоматический)
        if (!platforms.empty() && platforms.front().sprite.getPosition().y > 1000.0f)
        {
            platforms.erase(platforms.begin());

            float highestY = platforms.back().sprite.getPosition().y;
            float nextY = highestY - (150.0f + std::rand() % 100);

            platforms.push_back(spawnPlatform(platformtexture, nextY));
        }
        // 5. Проверка падения в бездну
        if (sahur.getPosition().y > 1000.0f) {
            std::cout << "GAME OVER! Your score: " << SCORE << std::endl;
            window.close(); // Пока просто закрываем окно, позже сделаем рестарт
        }
        // Телепорт по бокам экрана
        if (sahur.getPosition().x < -50.0f) sahur.setPosition({ 1000.0f, sahur.getPosition().y });
        if (sahur.getPosition().x > 1000.0f) sahur.setPosition({ -50.0f, sahur.getPosition().y });
        //////////////////////////
        ////////ОТРИСОВКА/////////
        //////////////////////////
        window.clear();
        window.draw(backgroundSprite); // Рисуем фон (он адаптируется)
        // РИСУЕМ ПЛАТФОРМЫ
        for (const auto& plat : platforms)
        {
            window.draw(plat.sprite);
        }
        window.draw(sahur);            // Рисуем человечка (он сохраняет пропорции 0.4f)
        window.draw(scoreText);        // 4. ТЕКСТ СЧЕТА (рисуем самым последним!)
        window.display();
    }
}