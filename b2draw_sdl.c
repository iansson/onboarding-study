#include "b2draw_sdl.h"

#include <math.h>

/* Convert a Box2D world position to SDL screen coordinates.
   This assumes the camera origin is (0, 0) and +Y points downward. */
static SDL_Point WorldToScreen(
    const SDLBox2DDebugDrawContext *context,
    b2Vec2 position)
{
    SDL_Point point = {
        (int)lroundf(position.x * context->pixelsPerMeter),
        (int)lroundf(position.y * context->pixelsPerMeter)
    };

    return point;
}

static void SetColor(
    SDL_Renderer *renderer,
    b2HexColor color)
{
    Uint8 r = (Uint8)((color >> 16) & 0xFF);
    Uint8 g = (Uint8)((color >> 8) & 0xFF);
    Uint8 b = (Uint8)(color & 0xFF);

    SDL_SetRenderDrawColor(renderer, r, g, b, 255);
}

/* Transform a polygon vertex from body-local to world coordinates. */
static b2Vec2 TransformVertex(
    b2WorldTransform transform,
    b2Vec2 vertex)
{
    b2Vec2 result;

    result.x = transform.p.x
        + transform.q.c * vertex.x
        - transform.q.s * vertex.y;

    result.y = transform.p.y
        + transform.q.s * vertex.x
        + transform.q.c * vertex.y;

    return result;
}

static void DrawPolygonCallback(
    b2WorldTransform transform,
    const b2Vec2 *vertices,
    int vertexCount,
    b2HexColor color,
    void *userContext)
{
    SDLBox2DDebugDrawContext *context =
        (SDLBox2DDebugDrawContext *)userContext;

    if (!context || !context->renderer || !vertices || vertexCount < 2)
        return;

    /* Box2D polygons have a small, bounded vertex count. */
    SDL_Point points[B2_MAX_POLYGON_VERTICES + 1];

    if (vertexCount > B2_MAX_POLYGON_VERTICES)
        return;

    for (int i = 0; i < vertexCount; ++i)
    {
        b2Vec2 worldVertex = TransformVertex(transform, vertices[i]);
        points[i] = WorldToScreen(context, worldVertex);
    }

    points[vertexCount] = points[0];

    SetColor(context->renderer, color);
    SDL_RenderDrawLines(context->renderer, points, vertexCount + 1);
}

static void DrawSolidPolygonCallback(
    b2WorldTransform transform,
    const b2Vec2 *vertices,
    int vertexCount,
    float radius,
    b2HexColor color,
    void *userContext)
{
    /* Outline-only rendering keeps the game's textures visible.
       The radius is the polygon's rounded-corner radius. */
    (void)radius;

    DrawPolygonCallback(
        transform, vertices, vertexCount, color, userContext);
}

static void DrawCircleAt(
    SDLBox2DDebugDrawContext *context,
    b2Vec2 center,
    float radius,
    b2HexColor color)
{
    if (!context || !context->renderer)
        return;

    SDL_Point screenCenter = WorldToScreen(context, center);
    int pixelRadius = (int)lroundf(radius * context->pixelsPerMeter);

    if (pixelRadius <= 0)
        return;

    SetColor(context->renderer, color);

    /* Draw a connected sequence of line segments. */
    const int segments = 48;
    const float twoPi = 6.2831853071795864769f;

    for (int i = 0; i < segments; ++i)
    {
        float a0 = twoPi * (float)i / (float)segments;
        float a1 = twoPi * (float)(i + 1) / (float)segments;

        int x0 = screenCenter.x + (int)lroundf(cosf(a0) * pixelRadius);
        int y0 = screenCenter.y + (int)lroundf(sinf(a0) * pixelRadius);
        int x1 = screenCenter.x + (int)lroundf(cosf(a1) * pixelRadius);
        int y1 = screenCenter.y + (int)lroundf(sinf(a1) * pixelRadius);

        SDL_RenderDrawLine(context->renderer, x0, y0, x1, y1);
    }
}

static void DrawCircleCallback(
    b2Pos center,
    float radius,
    b2HexColor color,
    void *userContext)
{
    SDLBox2DDebugDrawContext *context =
        (SDLBox2DDebugDrawContext *)userContext;

    DrawCircleAt(
        context,
        (b2Vec2){ center.x, center.y },
        radius,
        color);
}

static void DrawSolidCircleCallback(
    b2WorldTransform transform,
    b2Vec2 center,
    float radius,
    b2HexColor color,
    void *userContext)
{
    SDLBox2DDebugDrawContext *context =
        (SDLBox2DDebugDrawContext *)userContext;

    b2Vec2 worldCenter = TransformVertex(transform, center);

    DrawCircleAt(context, worldCenter, radius, color);

    /* Draw the circle's local X axis to show its orientation. */
    b2Vec2 axisEnd = {
        worldCenter.x + transform.q.c * radius,
        worldCenter.y + transform.q.s * radius
    };

    SDL_Point a = WorldToScreen(context, worldCenter);
    SDL_Point b = WorldToScreen(context, axisEnd);

    if (context && context->renderer)
    {
        SetColor(context->renderer, color);
        SDL_RenderDrawLine(context->renderer, a.x, a.y, b.x, b.y);
    }
}

static void DrawLineCallback(
    b2Pos p1,
    b2Pos p2,
    b2HexColor color,
    void *userContext)
{
    SDLBox2DDebugDrawContext *context =
        (SDLBox2DDebugDrawContext *)userContext;

    if (!context || !context->renderer)
        return;

    SDL_Point a = WorldToScreen(
        context, (b2Vec2){ p1.x, p1.y });

    SDL_Point b = WorldToScreen(
        context, (b2Vec2){ p2.x, p2.y });

    SetColor(context->renderer, color);
    SDL_RenderDrawLine(context->renderer, a.x, a.y, b.x, b.y);
}

b2DebugDraw SDLBox2D_CreateDebugDraw(
    SDLBox2DDebugDrawContext *context,
    SDL_Renderer *renderer,
    float pixelsPerMeter)
{
    if (context)
    {
        context->renderer = renderer;
        context->pixelsPerMeter = pixelsPerMeter;
    }

    b2DebugDraw debugDraw = b2DefaultDebugDraw();

    debugDraw.DrawPolygonFcn = DrawPolygonCallback;
    debugDraw.DrawSolidPolygonFcn = DrawSolidPolygonCallback;
    debugDraw.DrawCircleFcn = DrawCircleCallback;
    debugDraw.DrawSolidCircleFcn = DrawSolidCircleCallback;
    debugDraw.DrawLineFcn = DrawLineCallback;

    debugDraw.context = context;

    debugDraw.drawShapes = true;
    debugDraw.drawJoints = true;
    debugDraw.drawBounds = false;

    return debugDraw;
}
