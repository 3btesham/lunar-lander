#include "../scene.h"
#include "rocket.h"
#include "Explosion.h"

#ifndef LUNAR_LANDER_H
#define LUNAR_LANDER_H

constexpr int LEVEL_WIDTH = 18;
constexpr int LEVEL_HEIGHT = 12;

class LunarLander : public Scene {
    private:
        unsigned int level[LEVEL_HEIGHT][LEVEL_WIDTH] = {
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 2, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 2, 2, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
            0, 0, 0, 0, 2, 2, 2, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 2,
            0, 1, 1, 0, 2, 2, 2, 2, 2, 1, 0, 0, 0, 0, 1, 1, 0, 2,
            1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 0, 2, 2, 2, 2,
            2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
            2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2
        };

        float gravity;
        Rocket* player_rocket;
        Entity* Landscape;
        Explosion rocket_explosion;
        
        int win_cond = 0;
        float shutdown_timer = 0.0f;

        Sound rocket_flying;
        Sound rocket_crashing;

        bool isExploding = false;
        float explosionTimer = 0.0f;
        float explosionDuration = 1.0f;

        void resetRocket(Rocket* rocket);
        void draw_level_layout();
    public:
        LunarLander();
        ~LunarLander();
        void initialise();
        void update(float deltaTime);
        void win();
        void lose();
        void display_fuel();
        void checkTileCollision();
        void handleTileCollision(int tileType, float xDistance, float yDistance, Vector2 tilePos);
        void render();
        void shutdown();
};

#endif