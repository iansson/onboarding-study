#pragma once

#include <SDL2/SDL.h>
#include "box2d/include/box2d/box2d.h"

/*
 * Context passed to Box2D's debug-draw callbacks.
 * Keep this structure alive for as long as the b2DebugDraw is used.
 */
typedef struct SDLBox2DDebugDrawContext
{
    SDL_Renderer *renderer;
    float pixelsPerMeter;
} SDLBox2DDebugDrawContext;

/*
 * Initializes a Box2D 3.x debug-draw structure for SDL2.
 *
 * Example:
 *   SDLBox2DDebugDrawContext debugContext;
 *   b2DebugDraw debugDraw = SDLBox2D_CreateDebugDraw(
 *       &debugContext, renderer, 50.0f);
 *
 * Then, each frame:
 *   b2World_Draw(world, &debugDraw);
 */
b2DebugDraw SDLBox2D_CreateDebugDraw(
    SDLBox2DDebugDrawContext *context,
    SDL_Renderer *renderer,
    float pixelsPerMeter
);
