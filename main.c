
#include <stdio.h>
#include <math.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "box2d/include/box2d/box2d.h"
#include "b2draw_sdl.h"

#define SCALE 50.0f
#define MAX_BODIES 4096

#define WIDTH 800
#define HEIGHT 600

static b2WorldId world;
static b2BodyId bodies[MAX_BODIES];
static int body_count = 0;

/* Create the ground */
void createGround(float X, float Y)
{
    b2BodyDef body_def = b2DefaultBodyDef();

    body_def.position = (b2Vec2){
        X / SCALE,
        Y / SCALE};

    b2BodyId body = b2CreateBody(world, &body_def);

    b2Polygon shape = b2MakeBox(
        400.0f / SCALE,
        8.0f / SCALE);

    b2ShapeDef fixture_def = b2DefaultShapeDef();

    fixture_def.density = 0.0f;

    b2CreatePolygonShape(body, &fixture_def, &shape);

    bodies[body_count] = body;
    body_count++;
}

/* Create a box */
void createBox(int MouseX, int MouseY)
{
    if (body_count >= MAX_BODIES)
        return;

    b2BodyDef body_def = b2DefaultBodyDef();

    body_def.type = b2_dynamicBody;

    body_def.position = (b2Vec2){
        MouseX / SCALE,
        MouseY / SCALE};

    b2BodyId body = b2CreateBody(world, &body_def);

    b2Polygon shape = b2MakeBox(
        16.0f / SCALE,
        16.0f / SCALE);

    b2ShapeDef fixture_def = b2DefaultShapeDef();

    fixture_def.density = 1.0f;
    fixture_def.material.friction = 0.7f;

    b2CreatePolygonShape(body, &fixture_def, &shape);

    bodies[body_count++] = body;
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

    int result = 1;

    /* Create window */
    SDL_Window *window = SDL_CreateWindow(
        "SDL + Box2D",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH,
        HEIGHT,
        SDL_WINDOW_SHOWN);

    if (window)
    {

        SDL_Renderer *renderer = SDL_CreateRenderer(
            window,
            -1,
            SDL_RENDERER_ACCELERATED);

        if (renderer)
        {

            /* Load textures */
            SDL_Texture *ground_texture = IMG_LoadTexture(
                renderer, "assets/ground.png");

            SDL_Texture *box_texture = IMG_LoadTexture(
                renderer, "assets/box.png");

            if (ground_texture && box_texture)
            {
                /* Initialize physics */

                b2SetLengthUnitsPerMeter(1.0f);

                b2WorldDef world_def = b2DefaultWorldDef();

                world_def.gravity = (b2Vec2){
                    0.0f,
                    9.8f};

                world = b2CreateWorld(&world_def);

                createGround(400.0f, 500.0f);

                // /* Setup debug drawing */
                // b2DebugDraw debugDraw = b2DefaultDebugDraw();

                // debugDraw.drawShapes = true;
                // debugDraw.drawBounds = false;

                SDLBox2DDebugDrawContext debug_context;

                b2DebugDraw debug_draw = SDLBox2D_CreateDebugDraw(
                    &debug_context,
                    renderer,
                    SCALE);

                /* Main loop */
                int running = 1;
                SDL_Event event;

                while (running)
                {
                    /* Handle events */
                    while (SDL_PollEvent(&event))
                    {
                        if (event.type == SDL_QUIT)
                            running = 0;

                        /* Create a box on left mouse click */
                        if (event.type == SDL_MOUSEBUTTONDOWN &&
                            event.button.button == SDL_BUTTON_LEFT)
                        {
                            createBox(
                                event.button.x,
                                event.button.y);
                        }
                    }

                    /* Update physics */
                    b2World_Step(world, 1.0f / 60.0f, 4);

                    /* Clear screen */
                    SDL_SetRenderDrawColor(
                        renderer,
                        255, 255, 255, 255);

                    SDL_RenderClear(renderer);

                    /* Draw all bodies */
                    // for (int i = 0; i < BodyCount; i++)
                    // {
                    //     b2BodyId Body = Bodies[i];

                    //     b2Vec2 Position = b2Body_GetPosition(Body);
                    //     b2Rot Rotation = b2Body_GetRotation(Body);

                    //     float Angle = atan2f(
                    //         Rotation.s,
                    //         Rotation.c
                    //     ) * (180.0f / 3.14159265f);

                    //     SDL_Texture *Texture;
                    //     SDL_Rect Destination;

                    //     if (i == 0)
                    //     {
                    //         /* Draw the groudn */
                    //         Texture = GroundTexture;

                    //         Destination = (SDL_Rect){
                    //             (int)(Position.x * SCALE - 400),
                    //             (int)(Position.y * SCALE - 8),
                    //             WIDTH,
                    //             32
                    //         };
                    //     }
                    //     else
                    //     {
                    //         /* Draw a 32x32 box */
                    //         Texture = BoxTexture;

                    //         Destination = (SDL_Rect){
                    //             (int)(Position.x * SCALE - 16),
                    //             (int)(Position.y * SCALE - 16),
                    //             32,
                    //             32
                    //         };
                    //     }

                    //     SDL_RenderCopyEx(
                    //         Renderer,
                    //         Texture,
                    //         NULL,
                    //         &Destination,
                    //         Angle,
                    //         NULL,
                    //         SDL_FLIP_NONE
                    //     );
                    // }

                    b2World_Draw(world, &debug_draw);

                    /* Display frame */
                    SDL_RenderPresent(renderer);

                    SDL_Delay(16);
                }

                /* Cleanup physics */
                b2DestroyWorld(world);

                result = 0;
            } else {
                printf("Texture error: %s\n", IMG_GetError());
            }

             /* Cleanup textures */
            if (ground_texture)
                SDL_DestroyTexture(ground_texture);

            if (box_texture)
                SDL_DestroyTexture(box_texture);

            /* Cleanup renderer */
            SDL_DestroyRenderer(renderer);

        }
        /* Cleanup window */
        SDL_DestroyWindow(window);
    }

    IMG_Quit();
    SDL_Quit();

    return result;
}
