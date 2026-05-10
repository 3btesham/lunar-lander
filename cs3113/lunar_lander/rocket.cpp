#include "rocket.h"
#include <iostream>

Rocket::Rocket(Vector2 position, Vector2 scale, const char *textureFilepath, 
        TextureType textureType, Vector2 spriteSheetDimensions, std::map<Direction, 
        std::vector<int>> animationAtlas) 
    : Entity(position, scale, textureFilepath, textureType, spriteSheetDimensions, animationAtlas), rocket_thrust(11.0f), fuel(100.0f), max_fuel(100.0f) {

        setAcceleration({20, 0});
    }

Rocket::~Rocket() {}

void Rocket::launchUp(float deltaTime) {
    setDirection(UP);
    if (fuel <= 0.0f || !Alive || Landed) return;

    float currentAngle = (Entity::getAngle() - 90) * (3.14159f / 180.0f);

    Entity::setAcceleration({ rocket_thrust * cos(currentAngle), rocket_thrust * sin(currentAngle)});
    fuel -= 1.0f * deltaTime;
}

void Rocket::update(float deltaTime) {
    if (!Alive) return;

    Entity::update(deltaTime);
}

void Rocket::render() {
    if (!Alive) return;

    Entity::render();
}