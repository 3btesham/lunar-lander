#include "Explosion.h"
#include <cstring>

Explosion::Explosion() : mTexture({}), mFrameCount(0), mFrameWidth(0), 
                         mFrameHeight(0), mDuration(0.0f), mInitialized(false) {
    for (int i = 0; i < MAX_INSTANCES; i++) {
        mInstances[i].active = false;
    }
}

Explosion::~Explosion() {
    shutdown();
}

void Explosion::initialise(const char* texturePath, int frameCount, int framesPerRow, float duration) {
    if (mInitialized) {
        shutdown();
    }
    
    mTexture = LoadTexture(texturePath);
    mFrameCount = frameCount;
    mDuration = duration;
    
    // Calculate dimensions
    int rows = (frameCount + framesPerRow - 1) / framesPerRow;
    mFrameWidth = mTexture.width / framesPerRow;
    mFrameHeight = mTexture.height / rows;
    
    // Initialize all instances with the sprite sheet layout
    for (int i = 0; i < MAX_INSTANCES; i++) {
        mInstances[i].active = false;
        mInstances[i].mFramesPerRow = framesPerRow;
        mInstances[i].mRows = rows;
    }
    
    mInitialized = true;
}

void Explosion::shutdown() {
    if (mInitialized) {
        UnloadTexture(mTexture);
        mInitialized = false;
    }
}

void Explosion::create(Vector2 position, float scale) {
    if (!mInitialized) return;
    
    for (int i = 0; i < MAX_INSTANCES; i++) {
        if (!mInstances[i].active) {
            mInstances[i].position = position;
            mInstances[i].lifeTime = mDuration;
            mInstances[i].frameTime = 0.0f;
            mInstances[i].currentFrame = 0;
            mInstances[i].active = true;
            mInstances[i].Scale = scale;  // Store scale per explosion
            break;
        }
    }
}

void Explosion::update(float deltaTime) {
    if (!mInitialized) return;
    
    for (int i = 0; i < MAX_INSTANCES; i++) {
        if (mInstances[i].active) {
            mInstances[i].lifeTime -= deltaTime;
            mInstances[i].frameTime += deltaTime;
            
            // Calculate current frame based on time
            float frameDuration = mDuration / mFrameCount;
            mInstances[i].currentFrame = (int)(mInstances[i].frameTime / frameDuration);
            
            // Clamp to last frame
            if (mInstances[i].currentFrame >= mFrameCount) {
                mInstances[i].currentFrame = mFrameCount - 1;
            }
            
            // Deactivate when animation is complete
            if (mInstances[i].lifeTime <= 0.0f) {
                mInstances[i].active = false;
            }
        }
    }
}

void Explosion::render() {
    if (!mInitialized) return;
    
    for (int i = 0; i < MAX_INSTANCES; i++) {
        if (mInstances[i].active) {
            int frameCol = mInstances[i].currentFrame % mInstances[i].mFramesPerRow;
            int frameRow = mInstances[i].currentFrame / mInstances[i].mFramesPerRow;
            
            Rectangle sourceRect = {
                (float)(frameCol * mFrameWidth),
                (float)(frameRow * mFrameHeight),
                (float)mFrameWidth,
                (float)mFrameHeight
            };
            
            // Use per-instance scale
            float scaledWidth = mFrameWidth * mInstances[i].Scale;
            float scaledHeight = mFrameHeight * mInstances[i].Scale;
            
            Rectangle destRect = {
                mInstances[i].position.x - (scaledWidth / 2),
                mInstances[i].position.y - (scaledHeight / 2),
                scaledWidth,
                scaledHeight
            };
            
            float progress = mInstances[i].lifeTime / mDuration;
            Color tint = WHITE;
            if (progress < 0.2f) {
                unsigned char alpha = (unsigned char)(255 * (progress / 0.2f));
                tint = {255, 255, 255, alpha};
            }
            
            DrawTexturePro(mTexture, sourceRect, destRect, {0, 0}, 0.0f, tint);
        }
    }
}