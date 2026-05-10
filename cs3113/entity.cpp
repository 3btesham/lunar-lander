#include "Entity.h"
#include <iostream>

Entity::Entity() : mPosition {0.0f, 0.0f}, mMovement {0.0f, 0.0f},
                   mVelocity {0.0f, 0.0f}, mAcceleration {0.0f, 0.0f},
                   mScale {DEFAULT_SIZE, DEFAULT_SIZE},
                   mColliderDimensions {DEFAULT_SIZE, DEFAULT_SIZE}, 
                   mTexture {0}, mTextureType {SINGLE}, 
                   mSpriteSheetDimensions {}, mDirection {DOWN}, 
                   mAnimationAtlas {{}}, mAnimationIndices {}, mFrameSpeed {0}, mMovementType {INSTANT} {}


Entity::Entity(Vector2 position, Vector2 scale, const char *textureFilepath) : 
    mPosition {position}, mScale {scale}, mMovement {0.0f, 0.0f},
    mVelocity {0.0f, 0.0f}, mAcceleration {0.0f, 0.0f},
    mColliderDimensions {scale}, mTexture {LoadTexture(textureFilepath)},
    mTextureType {SINGLE}, mDirection {DOWN}, mAnimationAtlas {{}}, 
    mAnimationIndices {}, mFrameSpeed {0}, mSpeed {DEFAULT_SPEED}, 
    mAngle {0.0f}, mMovementType {INSTANT} {}

Entity::Entity(Vector2 position, Vector2 scale, const char *textureFilepath, 
        TextureType textureType, Vector2 spriteSheetDimensions, std::map<Direction, 
        std::vector<int>> animationAtlas) : mPosition {position}, 
        mVelocity {0.0f, 0.0f}, mAcceleration {0.0f, 0.0f},
        mMovement { 0.0f, 0.0f }, mScale {scale}, mColliderDimensions {scale}, 
        mTexture {LoadTexture(textureFilepath)}, mTextureType {ATLAS}, 
        mSpriteSheetDimensions {spriteSheetDimensions}, 
        mAnimationAtlas {animationAtlas}, mDirection {DOWN}, 
        mAnimationIndices {animationAtlas.at(DOWN)}, 
        mFrameSpeed {DEFAULT_FRAME_SPEED}, mAngle { 0.0f }, 
        mSpeed { DEFAULT_SPEED }, mMovementType {INSTANT} {}

Entity::Entity(Vector2 position, Vector2 scale, Texture2D texture) 
    : mPosition {position}, mScale {scale}, mMovement {0.0f, 0.0f},
      mVelocity {0.0f, 0.0f}, mAcceleration {0.0f, 0.0f},
      mColliderDimensions {scale}, mTexture {texture},  // Use existing texture
      mTextureType {SINGLE}, mDirection {DOWN}, mAnimationAtlas {{}}, 
      mAnimationIndices {}, mFrameSpeed {0}, mSpeed {DEFAULT_SPEED}, 
      mAngle {0.0f}, mMovementType {INSTANT} {
}

Entity::Entity(Vector2 position, Vector2 scale, Texture2D texture,
               TextureType textureType, Vector2 spriteSheetDimensions, 
               std::map<Direction, std::vector<int>> animationAtlas) 
    : mPosition {position}, mVelocity {0.0f, 0.0f}, mAcceleration {0.0f, 0.0f},
      mMovement {0.0f, 0.0f}, mScale {scale}, mColliderDimensions {scale}, 
      mTexture {texture},  
      mTextureType {textureType}, mSpriteSheetDimensions {spriteSheetDimensions}, 
      mAnimationAtlas {animationAtlas}, mDirection {DOWN}, 
      mAnimationIndices {animationAtlas.at(DOWN)}, 
      mFrameSpeed {DEFAULT_FRAME_SPEED}, mAngle {0.0f}, 
      mSpeed {DEFAULT_SPEED}, mMovementType {INSTANT} {
}

Entity::~Entity() { UnloadTexture(mTexture); };


void Entity::displayCollider() 
{
    Rectangle colliderBox = {
        mPosition.x - mColliderDimensions.x / 2.0f,  
        mPosition.y - mColliderDimensions.y / 2.0f,  
        mColliderDimensions.x,                        
        mColliderDimensions.y                        
    };

    DrawRectangleLines(
        colliderBox.x,      // Top-left X
        colliderBox.y,      // Top-left Y
        colliderBox.width,  // Width
        colliderBox.height, // Height
        GREEN               // Color
    );
}


bool Entity::isColliding(Entity *other) const 
{
    float xDistance = fabs(mPosition.x - other->getPosition().x) - 
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance = fabs(mPosition.y - other->getPosition().y) - 
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    if (xDistance < 0.0f && yDistance < 0.0f) return true;

    return false;
}

void Entity::checkCollisionX(Entity *collidableEntities, int collisionCheckCount)
{
    for (int i = 0; i < collisionCheckCount; i++)
    {
        Entity *collidableEntity = &collidableEntities[i];
        
        if (isColliding(collidableEntity))
        {

            float xDistance = fabs(mPosition.x - collidableEntity->mPosition.x);
            float xOverlap  = fabs(xDistance - (mColliderDimensions.x / 2.0f) - (collidableEntity->mColliderDimensions.x / 2.0f));
            
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(yDistance - (mColliderDimensions.y / 2.0f) - (collidableEntity->mColliderDimensions.y / 2.0f));

            if (yOverlap < Y_COLLISION_THRESHOLD) continue;

            // ...
        }
    }
}

void Entity::checkCollisionY(Entity *collidableEntities, int collisionCheckCount)
{
    for (int i = 0; i < collisionCheckCount; i++)
    {
        Entity *collidableEntity = &collidableEntities[i];
        
        if (isColliding(collidableEntity))
        {
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(yDistance - (mColliderDimensions.y / 2.0f) - (collidableEntity->mColliderDimensions.y / 2.0f));
            
            if (mVelocity.y > 0) 
            {
                mPosition.y -= yOverlap;
                mVelocity.y  = 0;
            } else if (mVelocity.y < 0) 
            {
                mPosition.y += yOverlap;
                mVelocity.y  = 0;
            }
        }
    }
}


void Entity::animate(float deltaTime)
{
    mAnimationTime += deltaTime;
    float framesPerSecond = 1.0f / mFrameSpeed;

    if (mAnimationTime >= framesPerSecond)
    {
        mAnimationTime = 0.0f;

        mCurrentFrameIndex++;
        mCurrentFrameIndex %= mAnimationIndices.size();
    }
}

void Entity::update(float deltaTime)
{
    if (mTextureType == ATLAS && !mAnimationAtlas.empty()) {
        auto it = mAnimationAtlas.find(mDirection);
        if (it != mAnimationAtlas.end()) {
            mAnimationIndices = it->second;
        }
    }

    if (mMovementType == ACCELERATION) {
        mVelocity.x += (mMovement.x * mSpeed + mAcceleration.x) * deltaTime;
        mVelocity.y += (mMovement.y * mSpeed + mAcceleration.y) * deltaTime;
    }

    else if (mMovementType == INSTANT) {
        mVelocity.x = mMovement.x * mSpeed;
        mVelocity.y = mMovement.y * mSpeed;

        mVelocity.x += mAcceleration.x * deltaTime;
        mVelocity.y += mAcceleration.y * deltaTime;

    }

    mPosition.x += mVelocity.x * deltaTime;
    mPosition.y += mVelocity.y * deltaTime;

    // checkCollisionX(other, num_of_collidable_entities);
    // checkCollisionY(other, num_of_collidable_entities);

    if (mTextureType == ATLAS && (mAlwaysAnimate || GetLength(&mMovement) != 0)) 
        animate(deltaTime);
}

void Entity::render()
{
    Rectangle textureArea;

    switch (mTextureType)
    {
        case SINGLE:
            // Whole texture (UV coordinates)
            textureArea = {
                // top-left corner
                0.0f, 0.0f,

                // bottom-right corner (of texture)
                static_cast<float>(mTexture.width),
                static_cast<float>(mTexture.height)
            };
            break;
        case ATLAS:
            textureArea = getUVRectangle(
                &mTexture, 
                mAnimationIndices[mCurrentFrameIndex], 
                mSpriteSheetDimensions.x, 
                mSpriteSheetDimensions.y
            );
        
        default: break;
    }

    Rectangle destinationArea = {
        mPosition.x,
        mPosition.y,
        static_cast<float>(mScale.x),
        static_cast<float>(mScale.y)
    };

    Vector2 originOffset = {
        static_cast<float>(mScale.x) / 2.0f,
        static_cast<float>(mScale.y) / 2.0f
    };

    DrawTexturePro(
        mTexture, 
        textureArea, destinationArea, originOffset,
        mAngle, WHITE
    );

    //displayCollider();
}

void Entity::setTexture(Texture2D newTexture ,TextureType textureType) {
    mTexture = newTexture;
    mTextureType = textureType;
}