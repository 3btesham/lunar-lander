#include "raylib.h"

#ifndef EXPLOSION_H
#define EXPLOSION_H

class Explosion {
private:
    struct ExplosionInstance {
        Vector2 position;
        float lifeTime;
        float frameTime;
        int currentFrame;
        bool active;
        int mFramesPerRow;
        int mRows;
        float Scale; 
    };

    static const int MAX_INSTANCES = 50;
    ExplosionInstance mInstances[MAX_INSTANCES];
    
    Texture2D mTexture;
    int mFrameCount;
    int mFrameWidth;
    int mFrameHeight;
    float mDuration;
    bool mInitialized;

public:
    Explosion();
    ~Explosion();
    
    void initialise(const char* texturePath, int frameCount, int framesPerRow, float duration);
    void shutdown();
    void create(Vector2 position, float Scale=1.0f);
    void update(float deltaTime);
    void render();
    bool isInitialized() const { return mInitialized; }
};

#endif