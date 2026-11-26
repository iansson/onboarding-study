
#include <stdio.h>
#include <math.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "box2d/include/box2d/box2d.h"

#define SCALE 50.0f
#define MAX_BODIES 4096

#define WIDTH 800
#define HEIGHT 600

static b2WorldId World;
static b2BodyId Bodies[MAX_BODIES];
static int BodyCount = 0;

/* Create the ground */
void CreateGround(float X, float Y)
{
    b2BodyDef BodyDef = b2DefaultBodyDef();

    BodyDef.position = (b2Vec2){
        X / SCALE,
        Y / SCALE
    };

    b2BodyId Body = b2CreateBody(World, &BodyDef);

    b2Polygon Shape = b2MakeBox(
        400.0f / SCALE,
        8.0f / SCALE
    );

    b2ShapeDef FixtureDef = b2DefaultShapeDef();

    FixtureDef.density = 0.0f;

    b2CreatePolygonShape(Body, &FixtureDef, &Shape);
    
    Bodies[BodyCount] = Body;
    BodyCount++;
}

/* Create a box */
void CreateBox(int MouseX, int MouseY)
{
    if (BodyCount >= MAX_BODIES)
        return;

    b2BodyDef BodyDef = b2DefaultBodyDef();

    BodyDef.type = b2_dynamicBody;

    BodyDef.position = (b2Vec2){
        MouseX / SCALE,
        MouseY / SCALE
    };

    b2BodyId Body = b2CreateBody(World, &BodyDef);

    b2Polygon Shape = b2MakeBox(
        16.0f / SCALE,
        16.0f / SCALE
    );

    b2ShapeDef FixtureDef = b2DefaultShapeDef();

    FixtureDef.density = 1.0f;
    FixtureDef.material.friction = 0.7f;

    b2CreatePolygonShape(Body, &FixtureDef, &Shape);

    Bodies[BodyCount++] = Body;
}

/* Main */
int main(void)
{
    /* Initialize SDL */
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL error: %s\n", SDL_GetError());
        return 1;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
    {
        printf("SDL_image error: %s\n", IMG_GetError());
        SDL_Quit();
        return 1;
    }

    /* Create window */
    SDL_Window *Window = SDL_CreateWindow(
        "SDL + Box2D",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH,
        HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!Window)
        goto cleanup_sdl;

    SDL_Renderer *Renderer = SDL_CreateRenderer(
        Window,
        -1,
        SDL_RENDERER_ACCELERATED
    );

    if (!Renderer)
        goto cleanup_window;

    /* Load textures */
    SDL_Texture *GroundTexture = IMG_LoadTexture(
        Renderer, "assets/ground.png"
    );

    SDL_Texture *BoxTexture = IMG_LoadTexture(
        Renderer, "assets/box.png"
    );

    if (!GroundTexture || !BoxTexture)
    {
        printf("Texture error: %s\n", IMG_GetError());
        goto cleanup_renderer;
    }

    /* Initialize physics */

    b2SetLengthUnitsPerMeter(1.0f);
    
    b2WorldDef WorldDef = b2DefaultWorldDef();

    WorldDef.gravity = (b2Vec2){
        0.0f,
        9.8f
    };

    World = b2CreateWorld(&WorldDef);

    CreateGround(400.0f, 500.0f);

    /* Main loop */
    int Running = 1;
    SDL_Event Event;

    while (Running)
    {
        /* Handle events */
        while (SDL_PollEvent(&Event))
        {
            if (Event.type == SDL_QUIT)
                Running = 0;

            /* Create a box on left mouse click */
            if (Event.type == SDL_MOUSEBUTTONDOWN &&
                Event.button.button == SDL_BUTTON_LEFT)
            {
                CreateBox(
                    Event.button.x,
                    Event.button.y
                );
            }
        }

        /* Update physics */
        b2World_Step(World, 1.0f / 60.0f, 4);

        /* Clear screen */
        SDL_SetRenderDrawColor(
            Renderer,
            255, 255, 255, 255
        );

        SDL_RenderClear(Renderer);

        /* Draw all bodies */
        for (int i = 0; i < BodyCount; i++)
        {
            b2BodyId Body = Bodies[i];

            b2Vec2 Position = b2Body_GetPosition(Body);
            b2Rot Rotation = b2Body_GetRotation(Body);

            float Angle = atan2f(
                Rotation.s,
                Rotation.c
            ) * (180.0f / 3.14159265f);

            SDL_Texture *Texture;
            SDL_Rect Destination;

            if (i == 0)
            {
                /* Draw the groudn */
                Texture = GroundTexture;

                Destination = (SDL_Rect){
                    (int)(Position.x * SCALE - 400),
                    (int)(Position.y * SCALE - 8),
                    WIDTH,
                    32
                };
            }
            else
            {
                /* Draw a 32x32 box */
                Texture = BoxTexture;

                Destination = (SDL_Rect){
                    (int)(Position.x * SCALE - 16),
                    (int)(Position.y * SCALE - 16),
                    32,
                    32
                };
            }

            SDL_RenderCopyEx(
                Renderer,
                Texture,
                NULL,
                &Destination,
                Angle,
                NULL,
                SDL_FLIP_NONE
            );
        }

        /* Display frame */
        SDL_RenderPresent(Renderer);

        SDL_Delay(16);
    }

    /* Cleanup physics */
    b2DestroyWorld(World);

    SDL_DestroyTexture(GroundTexture);
    SDL_DestroyTexture(BoxTexture);

cleanup_renderer:
    SDL_DestroyRenderer(Renderer);

cleanup_window:
    SDL_DestroyWindow(Window);

cleanup_sdl:
    IMG_Quit();
    SDL_Quit();

    return 0;
}
