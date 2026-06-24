#include <SFML/Graphics.hpp>
#include "service.h"
#include <iostream>
#include <vector>  // Для создания списка платформ
#include <cstdlib> // Для случайных чисел (rand)
#include <ctime>
/*
const float Xhitbox;
const float Yhitbox;
*/
/*
class SAHUR
{
    int PlayerSahurLevel;
    int maxHeight;
};
*/
struct Platform
{
    Platform() = default;
    sf::Sprite sprite;
    int lane; // Номер колонки (от 0 до 3)
    float XY_;

};

/*
void SahurJump() {

}
*/

Platform spawnPlatform(sf::Texture& texture, float startY)
{
    int randomLane = std::rand() % 4;
    float xPos = (randomLane * 250.0f) + 50.0f;
    sf::Sprite platformSprite(texture);
    platformSprite.setScale({ 0.2f, 0.2f }); // фиксированный масштаб героя
    platformSprite.setPosition({ xPos, startY });
    // Создаем и возвращаем объект СРАЗУ, без вызова пустой формы Platform plat;
    return Platform{ platformSprite, randomLane};
}

int main()
{
    //пренастройка
    sf::RenderWindow window(sf::VideoMode({ 1000, 1000 }), "SFML works!");
    window.setFramerateLimit(60); // Ограничиваем ФПС
    float speed_of_FALL_UP = 12.0f;
    float speed_left_right = 12.0f;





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
    sahur.setPosition({ 500.0f, 350.0f });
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

    // Первая платформа пониже, остальные строятся выше неё
    float currentY = 800.0f;
    for (int i = 0; i < 6; ++i) // Создадим сразу 6 платформ для старта
    {
        platforms.push_back(spawnPlatform(platformtexture, currentY));
        // Каждая следующая платформа на 150-200 пикселей выше предыдущей
        currentY -= (150.0f + std::rand() % 50);
    }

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
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
            // 1. Двигаем все платформы вниз
            for (auto& plat : platforms)
            {
                plat.sprite.move({ 0.f, speed_of_FALL_UP });
            }

            // 2. Проверяем, улетела ли нижняя платформа за экран
            if (!platforms.empty() && platforms.front().sprite.getPosition().y > 1000.0f)
            {
                // Удаляем улетевшую платформу
                platforms.erase(platforms.begin());

                // Получаем Y-координату самой верхней платформы (она сейчас последняя в векторе)
                float highestY = platforms.back().sprite.getPosition().y;

                // Генерируем новую платформу выше самой верхней на случайное расстояние (например, от 150 до 250 пикселей)
                float nextY = highestY - (150.0f + std::rand() % 100);

                platforms.push_back(spawnPlatform(platformtexture, nextY));
            }
        }
        /*
        else if (){

        }
        */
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
        window.display();
    }
}