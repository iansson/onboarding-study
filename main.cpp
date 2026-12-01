
#include <SFML/Graphics.hpp>
#include <box2d/box2d.h>

float const SCALE = 30.f;
float const SCREEN_WIDTH = 1920.f;
float const SCREEN_HEIGHT = 1080.f;

// Creates the ground
void createGround(b2World &world, float x, float y)
{
    b2BodyDef bodyDef{};
    bodyDef.position.Set(x / SCALE, y / SCALE);
    bodyDef.type = b2_staticBody;

    b2Body *body = world.CreateBody(&bodyDef);

    b2PolygonShape shape;
    shape.SetAsBox(
        (SCREEN_WIDTH / 2.f) / SCALE,
        (16.f / 2.f) / SCALE);

    b2FixtureDef fixtureDef{};
    fixtureDef.density = 0.f;
    fixtureDef.shape = &shape;

    body->CreateFixture(&fixtureDef);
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

void drawGround(sf::RenderWindow& window, b2Body* body, sf::Texture& groundTexture)
{
    sf::Sprite sprite;
    sprite.setTexture(groundTexture);

    sprite.setOrigin(
        SCREEN_WIDTH / 2.f,
        8.f
    );

    sprite.setPosition(
        body->GetPosition().x * SCALE,
        body->GetPosition().y * SCALE
    );

    sprite.setRotation(
        body->GetAngle() * 180.f / b2_pi
    );

    window.draw(sprite);
}

// Spawns a box at x and y
void createBox(b2World &world, int x, int y)
{

    // TODO: Set the position of the box
    // TODO: Make the body dynamic
    // TODO: Set box shape and size, dimensions should be 32x32
    // TODO: Set the density of the box to 1.f
    // TODO: Set the friction of the box to 0.7f

    b2BodyDef bodyDef;

    b2Body *body = world.CreateBody(&bodyDef);

    b2PolygonShape shape;

    b2FixtureDef fixtureDef{};

    body->CreateFixture(&fixtureDef);
}

int main()
{
    // Prepare the window
    sf::RenderWindow window(
        sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT),
        "Demo");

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

            // TODO: Create a box on mouse click
            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
            {
            }
        }

        // TODO: Simulate physics

        // Render
        window.clear(sf::Color::White);

        // TODO: Draw all bodies

        window.display();
    }

    return 0;
}
