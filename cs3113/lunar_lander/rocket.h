#include "../entity.h"

#ifndef ROCKET_H
#define ROCKET_H
class Rocket : public Entity {
    private:
        float rocket_thrust;
        float fuel;
        float max_fuel;

        bool Alive = true;
        bool Landed = false;
    public:
        Rocket(Vector2 position, Vector2 scale, const char *textureFilepath, 
            TextureType textureType, Vector2 spriteSheetDimensions, 
            std::map<Direction, std::vector<int>> animationAtlas);
        ~Rocket();

        void launchUp(float deltaTime);
        float getFuel() const { return fuel; }
        float getMaxFuel() const { return max_fuel; }

        bool isAlive() const { return Alive; }
        bool isLanded() const { return Landed; }

        void setFuel(float fuel) { this->fuel = fuel; }
        void setAlive(bool alive) { Alive = alive; }
        void setLanded(bool landed) { Landed = landed; }

        void update(float deltaTime);
        void render();
};

#endif