
#include <SFML/Graphics.hpp>
#include <box2d/box2d.h>

float const SCALE = 30.f;
float const SCREEN_WIDTH = 1920.f;
float const SCREEN_HEIGHT = 1080.f;

// Creates the ground
void createGround(b2World &world, float x, float y)
{
    // This function is incomplete
}

void drawBox(sf::RenderWindow &window, b2Body *body, sf::Texture &boxTexture)
{
    sf::Sprite sprite;
    sprite.setTexture(boxTexture);
    sprite.setOrigin(16.f, 16.f);

    sprite.setPosition(
        SCALE * body->GetPosition().x,
        SCALE * body->GetPosition().y);

    sprite.setRotation(
        body->GetAngle() * 180.f / b2_pi);

    window.draw(sprite);
}

void drawGround(sf::RenderWindow &window, b2Body *body, sf::Texture &groundTexture)
{
    sf::Sprite sprite;
    sprite.setTexture(groundTexture);

    sprite.setOrigin(
        SCREEN_WIDTH / 2.f,
        8.f);

    sprite.setPosition(
        body->GetPosition().x * SCALE,
        body->GetPosition().y * SCALE);

    sprite.setRotation(
        body->GetAngle() * 180.f / b2_pi);

    window.draw(sprite);
}

// Spawns a box at x and y
void createBox(b2World &world, int x, int y)
{
    // This function is incomplete
}

int main()
{
    // Prepare the window
    sf::RenderWindow window(
        sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT),
        "Demo");

    window.setFramerateLimit(60);

    // Prepare the world
    b2Vec2 gravity(0.f, 9.8f);
    b2World world(gravity);

    createGround(world, SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 200.f);

    // Main loop
    while (window.isOpen())
    {
        // Handle events
        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
            }
        }

        // Render
        window.clear(sf::Color::White);

        for (b2Body *bodyIterator = world.GetBodyList(); bodyIterator != 0; bodyIterator = bodyIterator->GetNext())
        {
            if (bodyIterator->GetType() == b2_dynamicBody)
            {
            }
            else
            {
            }
        }

        window.display();
    }

    return 0;
}
