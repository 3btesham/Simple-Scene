/**
* Author: Ebtesham Ahmed
* Assignment: Simple Scene
* Date due: 02/14/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/cs3113.h"

#include "CS3113/cs3113.h"
#include <math.h>

// Global Constants
constexpr int   SCREEN_WIDTH  = 2000,
                SCREEN_HEIGHT = 1200,
                FPS           = 60,
                SUN_SIZE      = 500,
                EARTH_SIZE    = 150,
                EARTH_FLOWER_OFFSET = 500,
                MOON_SIZE     = 75;

constexpr float MAX_AMP       = 10.0f,
                MOON_ORBIT_SPEED = 0.01f,
                EARTH_ORBIT_SPEED = 0.3f,
                SUN_ORBIT_RADIUS = 100.0f,
                MOON_ORBIT_RADIUS = 150.0f,
                EARTH_ORBIT_RADIUS = 50.0f;

constexpr char    BG_COLOUR[] = "#000000";
constexpr Vector2 ORIGIN      = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 };
constexpr Vector2 SUN_SCALE   = { (float) SUN_SIZE, (float) SUN_SIZE };
constexpr Vector2 EARTH_SCALE   = { (float) EARTH_SIZE, (float) EARTH_SIZE };
constexpr Vector2 MOON_SCALE   = { (float) MOON_SIZE, (float) MOON_SIZE };

constexpr char SUN_TEXTURE[]  = "assets/sun.png";
constexpr char EARTH_TEXTURE[]  = "assets/earth.png";
constexpr char MOON_TEXTURE[]  = "assets/moon.png";


// Global Variables
AppStatus gAppStatus     = RUNNING;
float     gSunScaleFactor   = SUN_SIZE,
          gSunAngle         = 0.0f,
          gSunOrbitTime     = 0.0f,
          gSunPulseTime     = 0.0f;

float     gEarthScaleFactor = EARTH_SIZE,
          gEarthAngle       = 0.0f;

float     gMoonScaleFactor  = MOON_SIZE,
          gMoonAngle        = 0.0f;

Vector2   gSunPosition   = ORIGIN,
          gEarthPosition = ORIGIN,
          gMoonPosition  = ORIGIN;

Vector2   gSunScale         = SUN_SCALE;
Vector2   gEarthScale       = EARTH_SCALE;
Vector2   gMoonScale        = MOON_SCALE;

float     gPreviousTicks = 0.0f;

Texture2D gSunTexture,
          gEarthTexture,
          gMoonTexture;

void initialise();
void processInput();
void update();
void render();
void shutdown();

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Textures");

    gSunTexture = LoadTexture(SUN_TEXTURE);
    gEarthTexture = LoadTexture(EARTH_TEXTURE);
    gMoonTexture = LoadTexture(MOON_TEXTURE);

    SetTargetFPS(FPS);
}

void processInput() 
{
    if (WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() 
{
    // Delta time
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    //sun transformations
    gSunPulseTime += 1.0f * deltaTime;
    gSunOrbitTime += 0.5f * deltaTime;
    gSunAngle += 10.0f * deltaTime; //rotation
    gSunScale = {
        SUN_SCALE.x + MAX_AMP * cos(gSunPulseTime),
        SUN_SCALE.y + MAX_AMP * cos(gSunPulseTime)
    }; //pulsing behavior
    gSunPosition.x = ORIGIN.x + SUN_ORBIT_RADIUS * cos(gSunPulseTime);
    gSunPosition.y = ORIGIN.y + SUN_ORBIT_RADIUS * sin(2 * gSunPulseTime); //figure 8 translation around the origin

    //moon transformations
    gMoonAngle += MOON_ORBIT_SPEED * deltaTime;
    gMoonPosition.x = gEarthPosition.x + MOON_ORBIT_RADIUS * cos(gMoonAngle);
    gMoonPosition.y = gEarthPosition.y + MOON_ORBIT_RADIUS * sin(gMoonAngle); //simple orbit around the earth

    //earth transformations
    gEarthAngle += EARTH_ORBIT_SPEED * deltaTime;
    float floral_orbit = EARTH_FLOWER_OFFSET + EARTH_ORBIT_RADIUS * cos(3 * gEarthAngle);
    gEarthPosition.x = gSunPosition.x + floral_orbit * cos(gEarthAngle);
    gEarthPosition.y = gSunPosition.y + floral_orbit * sin(gEarthAngle); //floral pattern orbit around the sun with 5 petals
}

void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));

    Rectangle SuntextureArea = {
        0.0f, 0.0f,

        static_cast<float>(gSunTexture.width),
        static_cast<float>(gSunTexture.height)
    };

    Rectangle EarthtextureArea = {
        0.0f, 0.0f,

        static_cast<float>(gEarthTexture.width),
        static_cast<float>(gEarthTexture.height)
    };

    Rectangle MoontextureArea = {
        0.0f, 0.0f,

        static_cast<float>(gMoonTexture.width),
        static_cast<float>(gMoonTexture.height)
    };

    Rectangle SundestinationArea = {
        gSunPosition.x,
        gSunPosition.y,
        static_cast<float>(gSunScale.x),
        static_cast<float>(gSunScale.y)
    };

    Rectangle EarthdestinationArea = {
        gEarthPosition.x,
        gEarthPosition.y,
        static_cast<float>(gEarthScale.x),
        static_cast<float>(gEarthScale.y)
    };

    Rectangle MoondestinationArea = {
        gMoonPosition.x,
        gMoonPosition.y,
        static_cast<float>(gMoonScale.x),
        static_cast<float>(gMoonScale.y)
    };

    Vector2 SunobjectOrigin = {
        static_cast<float>(gSunScale.x) / 2.0f,
        static_cast<float>(gSunScale.y) / 2.0f
    };

    Vector2 EarthobjectOrigin = {
        static_cast<float>(gEarthScale.x) / 2.0f,
        static_cast<float>(gEarthScale.y) / 2.0f
    };

    Vector2 MoonobjectOrigin = {
        static_cast<float>(gMoonScale.x) / 2.0f,
        static_cast<float>(gMoonScale.y) / 2.0f
    };

    DrawTexturePro(
        gSunTexture, 
        SuntextureArea, 
        SundestinationArea, 
        SunobjectOrigin, 
        gSunAngle, 
        WHITE
    );

    DrawTexturePro(
        gEarthTexture, 
        EarthtextureArea, 
        EarthdestinationArea, 
        EarthobjectOrigin, 
        gEarthAngle, 
        WHITE
    );

    DrawTexturePro(
        gMoonTexture, 
        MoontextureArea, 
        MoondestinationArea, 
        MoonobjectOrigin, 
        gMoonAngle, 
        WHITE
    );

    EndDrawing();
}

void shutdown() 
{ 
    CloseWindow(); 
    UnloadTexture(gSunTexture);
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}