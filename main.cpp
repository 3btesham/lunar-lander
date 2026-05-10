/**
* Author: Ebtesham Ahmed
* Assignment: Lunar Lander
* Date due: May 12th, 2026 11:59 PM
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include <vector>
#include "cs3113/Entity.h"
#include "cs3113/Scene.h"
#include "cs3113/lunar_lander/lunar_lander.h"
#include "cs3113/cs3113.h"
#include <iostream>
#include <math.h>

//Const Values
constexpr int SCREEN_WIDTH = 1800;
constexpr int SCREEN_HEIGHT = 1200;
constexpr int FPS = 60;

constexpr Vector2 ORIGIN = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
constexpr Vector2 SCREEN_SCALE = { SCREEN_WIDTH, SCREEN_HEIGHT };

constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;

//Global Variables
AppStatus gAppStatus = RUNNING;
float gPreviousTicks = 0.0f;
float gTimeAccumulator = 0.0f;
int nextSceneID = 0;

Scene *gCurrentScene = nullptr;
std::vector<Scene*> gScenes;

LunarLander *gLunarLander = nullptr;

//Function Declarations
void switchToScene(Scene *scene);
void initialise();
void processInput();
void update();
void render();
void shutdown();


//Function Definitions
void switchToScene(Scene *scene) {
    if (gCurrentScene != nullptr) gCurrentScene->shutdown();
    gCurrentScene = scene;
    gCurrentScene->initialise();
}


void initialise() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Lunar Lander");
    InitAudioDevice();

    gLunarLander = new LunarLander();
    gScenes.push_back(gLunarLander);

    switchToScene(gLunarLander);
    SetTargetFPS(FPS);
}


void processInput() {
    if (WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() {
    float ticks = (float) GetTime();          
    float deltaTime = ticks - gPreviousTicks; 
    gPreviousTicks = ticks;

    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        gCurrentScene->update(FIXED_TIMESTEP);
        deltaTime -= FIXED_TIMESTEP;
    }

    gTimeAccumulator = deltaTime;
}

void render() {
    BeginDrawing();

    gCurrentScene->render();

    EndDrawing();
}


void shutdown() {
    delete gLunarLander;
    gLunarLander = nullptr;

    for (int i = 0; i < gScenes.size(); i++) {
        gScenes[i] = nullptr;
    }

    CloseAudioDevice();
    CloseWindow();
}


//Main Function
int main(void) {
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();

        int id = gCurrentScene->getState().nextSceneID;
        if (id >= 0 && id < gScenes.size() && gScenes[id] != gCurrentScene) {
            switchToScene(gScenes[id]);
        }

        render();
    }

    shutdown();

    return 0;
}