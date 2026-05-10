#include "lunar_lander.h"

LunarLander::LunarLander() : Scene(), gravity(8.0f) {}
LunarLander::~LunarLander() {}

void LunarLander::resetRocket(Rocket* rocket) {
    rocket->setPosition({ 50.0f, 0.0f });
    rocket->setVelocity({ 0.0f, 0.0f });
    rocket->setAlive(true);
    rocket->setLanded(false);
    rocket->setAngle(0.0f);
    rocket->setFuel(rocket->getMaxFuel());
}

void LunarLander::display_fuel() {
    float barWidth = 300.0f;
    float barHeight = 30.0f;
    float healthRatio = player_rocket->getFuel() / player_rocket->getMaxFuel();

    Vector2 barPosition = { 1400.0f, 100.0f };

    DrawText("Fuel", barPosition.x - 75, barPosition.y, 30, WHITE);

    DrawRectangle(barPosition.x, barPosition.y, barWidth, barHeight, GRAY);
    DrawRectangle(barPosition.x, barPosition.y, barWidth * healthRatio, barHeight, WHITE);
}

void LunarLander::win() {

    DrawText("YOU WIN!", 650, 100, 100, GREEN);
}

void LunarLander::lose() {

    DrawText("YOU LOSE!", 600, 100, 100, RED);
}

void LunarLander::checkTileCollision() {
    // Get rocket's bounding box
    Vector2 rocketPos = player_rocket->getPosition();
    Vector2 rocketCollider = player_rocket->getColliderDimensions();
    
    // Check collision with each solid tile
    for (int y = 0; y < LEVEL_HEIGHT; y++) {
        for (int x = 0; x < LEVEL_WIDTH; x++) {
            int tileType = level[y][x];
            if (tileType == 0) continue;  // Skip empty tiles
            
            // Create a temporary entity for the tile
            Vector2 tilePos = { x * 100.0f + 50.0f, y * 100.0f + 50.0f };  // Center of tile
            Vector2 tileCollider = { 100.0f, 100.0f };  // Full tile size
            
            // Calculate distance using your collision logic
            float xDistance = fabs(rocketPos.x - tilePos.x) - 
                ((rocketCollider.x + tileCollider.x) / 2.0f);
            float yDistance = fabs(rocketPos.y - tilePos.y) - 
                ((rocketCollider.y + tileCollider.y) / 2.0f);
            
            if (xDistance < 0.0f && yDistance < 0.0f) {
                // Collision detected!
                handleTileCollision(tileType, xDistance, yDistance, tilePos);
                return;  
            }
        }
    }
}

void LunarLander::handleTileCollision(int tileType, float xDistance, float yDistance, Vector2 tilePos) {
    Vector2 rocketPos = player_rocket->getPosition();
    Vector2 rocketCollider = player_rocket->getColliderDimensions();
    
    float verticalSpeed = fabs(player_rocket->getVelocity().y);
    
    if (tileType == 1) {  
        float rocketAngle = player_rocket->getAngle();
        bool isUpright = (rocketAngle >= 0 && rocketAngle <= 15) ||
                            (rocketAngle >= 345 && rocketAngle <= 360);

        if (verticalSpeed <= 25.0f && isUpright && !player_rocket->isLanded()) { //Landing
            player_rocket->setLanded(true);
            player_rocket->setVelocity({0.0f, 0.0f});
            player_rocket->setAcceleration({0.0f, 0.0f});
            win_cond = 2;
            shutdown_timer = 2.0f;
        } 
        else if (verticalSpeed > 25.0f || !isUpright) { //crash
            rocket_explosion.create(player_rocket->getPosition(), 1.0f);
            PlaySound(rocket_crashing);
            player_rocket->setAlive(false);
            resetRocket(player_rocket);
            win_cond = 1;
            shutdown_timer = 2.0f;
        }
    } 
    else if (tileType == 2) { // crash
        rocket_explosion.create(player_rocket->getPosition(), 1.0f);  
        PlaySound(rocket_crashing);
        player_rocket->setAlive(false);
        resetRocket(player_rocket);
        win_cond = 1;
        shutdown_timer = 2.0f;
    }
}

void LunarLander::draw_level_layout() {
    float tileSizeX = 100.0f;
    float tileSizeY = 100.0f;
    for (int y = 0; y < LEVEL_HEIGHT; y++) {
        for (int x = 0; x < LEVEL_WIDTH; x++) {
            Vector2 pos = { x * tileSizeX, y * tileSizeY };
            
            switch(level[y][x]) {
                case 0: 
                    break;
                case 1: 
                    DrawRectangleLines(pos.x, pos.y, tileSizeX, tileSizeY, RED);
                    break;
                case 2: 
                    DrawRectangleLines(pos.x, pos.y, tileSizeX, tileSizeY, BLUE);
                    break;
                case 3: 
                    DrawRectangle(pos.x, pos.y, tileSizeX, tileSizeY, LIGHTGRAY);
                    break;
                case 4: 
                    DrawRectangle(pos.x, pos.y, tileSizeX, tileSizeY, RED);
                    break;
            }
        }
    }
}

void LunarLander::initialise() {
    mGameState.nextSceneID = 6;

    mGameState.bgm = LoadMusicStream("assets/lunar_lander/lunar_lander_bgm.mp3");
    SetMusicVolume(mGameState.bgm, 0.5f);
    PlayMusicStream(mGameState.bgm);

    Texture2D rocket = LoadTexture("assets/lunar_lander/rocket_sprites.png");

    rocket_flying = LoadSound("assets/lunar_lander/rocket_flying.mp3");
    rocket_crashing = LoadSound("assets/lunar_lander/rocket_crashing.mp3");

    mGameState.background = new Entity(
        { 900.0f, 600.0f },
        { 1800.0f, 1200.0f },
        "assets/lunar_lander/bg.png"
    );

    Landscape = new Entity(
        { 900.0f, 700.0f },
        { 1800.0f, 1200.0f },
        "assets/lunar_lander/landscape.png"
    );

    std::map<Direction, std::vector<int>> RocketanimationAtlas = {
        {UP, {1,2,3}},
        {RIGHT, {0, 0, 0}},
        {DOWN, {0, 0, 0}},
        {LEFT, {0, 0, 0}}
    };


    player_rocket = new Rocket(
        { 50.0f, 0.0f },
        { 50.0f, 50.0f },
        "assets/lunar_lander/rocket_sprites.png",
        ATLAS,
        {4, 1},
        RocketanimationAtlas
    );
    player_rocket->setMovementType(ACCELERATION);

    rocket_explosion.initialise("assets/lunar_lander/rocket_explosion.png", 6, 3, 1.0f);
}


void LunarLander::update(float deltaTime) {
    UpdateMusicStream(mGameState.bgm);

    if (!player_rocket->isAlive()) return;


    if (IsKeyDown(KEY_W)) {
        if (!IsSoundPlaying(rocket_flying)) {
            PlaySound(rocket_flying);
        }

        player_rocket->animate(deltaTime);

        player_rocket->launchUp(deltaTime);
    }

    else if (!player_rocket->isLanded() && player_rocket->isAlive()) {
        StopSound(rocket_flying);
        player_rocket->setDirection(DOWN);
        player_rocket->setAcceleration({ player_rocket->getAcceleration().x, gravity });
    }

    if (IsKeyDown(KEY_A) && player_rocket->isAlive() && !player_rocket->isLanded()) {
        float currentAngle = player_rocket->getAngle();
        currentAngle -= 1.0f;
        player_rocket->setAngle(currentAngle);
    }

    if (IsKeyDown(KEY_D) && player_rocket->isAlive() && !player_rocket->isLanded()) {
        float currentAngle = player_rocket->getAngle();
        currentAngle += 1.0f;
        player_rocket->setAngle(currentAngle);
    }

    if (shutdown_timer) {
        shutdown_timer -= deltaTime;

        if (shutdown_timer <= 0.0f) {
            shutdown();
        }
    }

    checkTileCollision();

    mGameState.background->update(deltaTime);
    Landscape->update(deltaTime);
    player_rocket->update(deltaTime);

    rocket_explosion.update(deltaTime);
}


void LunarLander::render() {
    ClearBackground(ColorFromHex(mBGColourHexCode));
    
    mGameState.background->render();
    Landscape->render();

    player_rocket->render();

    rocket_explosion.render();

    display_fuel();
    if (win_cond == 1) {
        lose();
    }
    else if (win_cond == 2) {
        win();
    }
}


void LunarLander::shutdown() {
    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};
    delete mGameState.background;
    mGameState.background = nullptr;
    delete Landscape;
    Landscape = nullptr;
    delete player_rocket;
    player_rocket = nullptr;
}