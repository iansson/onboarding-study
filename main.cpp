
#include <SFML/Graphics.hpp>
#include <box2d/box2d.h>
#include "b2GLDraw.h"

float const SCALE = 30.f;
float const SCREEN_WIDTH = 1920.f;
float const SCREEN_HEIGHT = 1080.f;

// Creates the ground
void createGround(b2World& world, float x, float y)
{
    b2BodyDef bodyDef{};
    bodyDef.position.Set(x / SCALE, y / SCALE);
    bodyDef.type = b2_staticBody;

    b2Body* body = world.CreateBody(&bodyDef);

    b2PolygonShape shape;
    shape.SetAsBox(
        (SCREEN_WIDTH / 2.f) / SCALE,
        (16.f / 2.f) / SCALE
    );

    b2FixtureDef fixtureDef{};
    fixtureDef.density = 0.f;
    fixtureDef.shape = &shape;

    body->CreateFixture(&fixtureDef);
}

// Spawns a box at x and y
void createBox(b2World& world, int x, int y)
{
    float width = 32.f;
    float height = 32.f;

    b2BodyDef bodyDef;
    bodyDef.position.Set(x / SCALE, y / SCALE);
    bodyDef.type = b2_dynamicBody;

    b2Body* body = world.CreateBody(&bodyDef);

    b2PolygonShape shape;
    shape.SetAsBox(
        (width / 2.f) / SCALE,
        (height / 2.f) / SCALE
    );

    b2FixtureDef fixtureDef{};
    fixtureDef.density = 1.f;
    fixtureDef.friction = 0.7f;
    fixtureDef.shape = &shape;

    body->CreateFixture(&fixtureDef);
}

int main()
{
    // Prepare the window
    sf::RenderWindow window(
        sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT),
        "Test"
    );

    window.setFramerateLimit(60);

    // Load textures
    sf::Texture groundTexture;
    sf::Texture boxTexture;

    if (!groundTexture.loadFromFile("assets/ground.png") ||
        !boxTexture.loadFromFile("assets/box.png"))
    {
        return -1;
    }

    // Prepare the world
    b2Vec2 gravity(0.f, 9.8f);
    b2World world(gravity);

    // createGround(world, 400.f, 500.f);

    createGround(world, SCREEN_WIDTH / 2.f, SCREEN_HEIGHT - 200.f);

    b2GLDraw fooDrawInstance;
	world.SetDebugDraw(&fooDrawInstance);
	uint32 flags = 0;
	flags += b2Draw::e_shapeBit;
	flags += b2Draw::e_jointBit;
	flags += b2Draw::e_aabbBit;
	flags += b2Draw::e_pairBit;
	flags += b2Draw::e_centerOfMassBit;
	fooDrawInstance.SetFlags(flags);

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

            // Spawn one box per mouse click
            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
                createBox(
                    world,
                    event.mouseButton.x,
                    event.mouseButton.y
                );
            }
        }

        // Simulate physics
        world.Step(1.0f / 30.0f, 8, 3);

        // Render
        window.clear(sf::Color::White);

        for (b2Body* body = world.GetBodyList();
             body != nullptr;
             body = body->GetNext())
        {
            if (body->GetType() == b2_dynamicBody)
            {
                sf::Sprite sprite;
                sprite.setTexture(boxTexture);
                sprite.setOrigin(16.f, 16.f);

                sprite.setPosition(
                    SCALE * body->GetPosition().x,
                    SCALE * body->GetPosition().y
                );

                sprite.setRotation(
                    body->GetAngle() * 180.f / b2_pi
                );

                window.draw(sprite);
            }
            else
            {
                sf::Sprite groundSprite;
                groundSprite.setTexture(groundTexture);
                groundSprite.setOrigin(SCREEN_WIDTH / 2.f, 8.f);

                groundSprite.setPosition(
                    body->GetPosition().x * SCALE,
                    body->GetPosition().y * SCALE
                );

                groundSprite.setRotation(
                    body->GetAngle() * 180.f / b2_pi
                );

                window.draw(groundSprite);
            }
        }

        world.DebugDraw();

        window.display();
    }

    return 0;
}
